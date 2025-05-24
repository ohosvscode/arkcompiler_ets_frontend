/**
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "compilerImpl.h"
#include <string>

#include "es2panda.h"
#include "ast_verifier/ASTVerifier.h"
#include "checker/ETSAnalyzer.h"
#include "checker/TSAnalyzer.h"
#include "checker/TSchecker.h"
#include "checker/ETSchecker.h"
#include "checker/ASchecker.h"
#include "checker/JSchecker.h"
#include "compiler/core/compileQueue.h"
#include "compiler/core/compilerImpl.h"
#include "compiler/core/pandagen.h"
#include "compiler/core/ETSCompiler.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/JSCompiler.h"
#include "compiler/core/JSemitter.h"
#include "compiler/core/ETSemitter.h"
#include "compiler/lowering/phase.h"
#include "compiler/lowering/scopesInit/scopesInitPhase.h"
#include "compiler/lowering/checkerPhase.h"
#include "compiler/lowering/resolveIdentifiers.h"
#include "compiler/lowering/ets/insertOptionalParametersAnnotation.h"
#include "evaluate/scopedDebugInfoPlugin.h"
#include "generated/isa.h"
#include "parser/parserImpl.h"
#include "parser/JSparser.h"
#include "parser/ASparser.h"
#include "parser/TSparser.h"
#include "parser/ETSparser.h"
#include "parser/program/program.h"
#include "public/public.h"
#include "util/ustring.h"
#include "varbinder/JSBinder.h"
#include "varbinder/ASBinder.h"
#include "varbinder/TSBinder.h"
#include "varbinder/ETSBinder.h"

namespace ark::es2panda::compiler {

void CompilerImpl::HandleContextLiterals(public_lib::Context *context)
{
    auto *emitter = context->emitter;

    uint32_t index = 0;
    for (const auto &buff : context->contextLiterals) {
        emitter->AddLiteralBuffer(buff, index++);
    }

    emitter->LiteralBufferIndex() += context->contextLiterals.size();
}

ark::pandasm::Program *CompilerImpl::Emit(public_lib::Context *context)
{
    HandleContextLiterals(context);

    queue_.Schedule(context);

    /* Main thread can also be used instead of idling */
    queue_.Consume();
    auto *emitter = context->emitter;
    queue_.Wait([emitter](CompileJob *job) { emitter->AddProgramElement(job->GetProgramElement()); });

    return emitter->Finalize(context->config->options->IsDumpDebugInfo(), Signatures::ETS_GLOBAL);
}

template <typename CodeGen, typename RegSpiller, typename FunctionEmitter, typename Emitter, typename AstCompiler>
static public_lib::Context::CodeGenCb MakeCompileJob()
{
    return [](public_lib::Context *context, varbinder::FunctionScope *scope,
              compiler::ProgramElement *programElement) -> void {
        RegSpiller regSpiller;
        ArenaAllocator allocator(SpaceType::SPACE_TYPE_COMPILER, nullptr, true);
        AstCompiler astcompiler;
        compiler::SetPhaseManager(context->phaseManager);
        CodeGen cg(&allocator, &regSpiller, context, std::make_tuple(scope, programElement, &astcompiler));
        FunctionEmitter funcEmitter(&cg, programElement);
        funcEmitter.Generate();
    };
}

static bool CheckOptionsBeforePhase(const util::Options &options, const parser::Program &program,
                                    const std::string &name)
{
    if (options.GetDumpBeforePhases().count(name) > 0U) {
        std::cout << "Before phase " << name << ":\n";
        std::cout << program.Dump() << std::endl;
    }

    if (options.GetDumpEtsSrcBeforePhases().count(name) > 0U) {
        std::cout << "Before phase " << name << " ets source:\n";
        std::cout << program.Ast()->DumpEtsSrc() << std::endl;
    }

    return options.GetExitBeforePhase() == name;
}

void HandleGenerateDecl(const parser::Program &program, util::DiagnosticEngine &diagnosticEngine,
                        const std::string &outputPath, bool isIsolatedDeclgen)
{
    std::ofstream outFile(outputPath);
    if (!outFile.is_open()) {
        diagnosticEngine.LogFatalError(diagnostic::OPEN_FAILED, util::DiagnosticMessageParams {outputPath},
                                       lexer::SourcePosition());
        return;
    }
    std::string result;
    if (!isIsolatedDeclgen) {
        result = program.Ast()->DumpDecl();
    } else {
        result = program.Ast()->IsolatedDumpDecl();
    }

    result.erase(0, result.find_first_not_of('\n'));

    outFile << result;
    outFile.close();
}

static bool CheckOptionsAfterPhase(const util::Options &options, const parser::Program &program,
                                   const std::string &name)
{
    if (options.GetDumpAfterPhases().count(name) > 0U) {
        std::cout << "After phase " << name << ":\n";
        std::cout << program.Dump() << std::endl;
    }

    if (options.GetDumpEtsSrcAfterPhases().count(name) > 0U) {
        std::cout << "After phase " << name << " ets source:\n";
        std::cout << program.Ast()->DumpEtsSrc() << std::endl;
    }

    return options.GetExitAfterPhase() == name;
}

static bool DoIsolatedDeclgenCheck(const util::Options &options, const std::string &phaseName,
                                   checker::IsolatedDeclgenChecker &isolatedDeclgenChecker,
                                   public_lib::Context &context)
{
    if (!options.IsGenerateDeclEnableIsolated()) {
        return true;
    }
    if (phaseName == compiler::ResolveIdentifiers::NAME) {
        isolatedDeclgenChecker.CheckBeforeChecker();
        if (context.diagnosticEngine->IsAnyError()) {
            return false;
        }
    }

    if (phaseName == compiler::CheckerPhase::NAME) {
        isolatedDeclgenChecker.CheckAfterChecker();
        if (context.diagnosticEngine->IsAnyError()) {
            return false;
        }
    }

    return true;
}

static bool RunVerifierAndPhases(public_lib::Context &context, parser::Program &program)
{
    auto &options = const_cast<util::Options &>(*context.config->options);
    const auto verifierEachPhase = options.IsAstVerifierEachPhase();
    ast_verifier::ASTVerifier verifier(context, program);
    checker::IsolatedDeclgenChecker isolatedDeclgenChecker(*context.diagnosticEngine, program);
    if (options.IsGenerateDeclEnableIsolated()) {
        options.SetGenerateDeclEnabled(true);
    }
    bool skipPhase = false;
    while (auto phase = context.phaseManager->NextPhase()) {
        const auto name = std::string {phase->Name()};
        skipPhase = options.GetSkipPhases().count(name) > 0 ||
                    (options.IsGenerateDeclEnableIsolated() &&
                     phase->Name() == compiler::InsertOptionalParametersAnnotation::NAME);
        if (skipPhase) {
            continue;
        }
        if (options.IsGenerateDeclEnableIsolated() && name == "plugins-after-check") {
            return false;
        }
        if (CheckOptionsBeforePhase(options, program, name) || !phase->Apply(&context, &program) ||
            CheckOptionsAfterPhase(options, program, name)) {
            return false;
        }
        if (!DoIsolatedDeclgenCheck(options, name, isolatedDeclgenChecker, context)) {
            return false;
        }
        if (!options.IsGenerateDeclEnableIsolated()) {
            verifier.IntroduceNewInvariants(phase->Name());
        }
        if (verifierEachPhase || options.HasVerifierPhase(phase->Name())) {
            verifier.Verify(phase->Name());
        }
        // Stop lowerings processing after Checker phase if any error happened.
        if (phase->Name() == compiler::CheckerPhase::NAME && context.diagnosticEngine->IsAnyError()) {
            return false;
        }
        if (options.IsGenerateDeclEnabled() && name == compiler::CheckerPhase::NAME) {
            std::string path;
            if (!options.WasSetGenerateDeclPath()) {
                path = ark::os::RemoveExtension(util::BaseName(options.SourceFileName())).append(".d.ets");
            } else {
                path = options.GetGenerateDeclPath();
            }
            HandleGenerateDecl(program, *context.diagnosticEngine, path, options.IsGenerateDeclEnableIsolated());
        }
    }
    return true;
}

static bool RunPhases(public_lib::Context &context, parser::Program &program)
{
    const auto &options = *context.config->options;

    while (auto phase = context.phaseManager->NextPhase()) {
        const auto name = std::string {phase->Name()};
        if (options.GetSkipPhases().count(name) > 0) {
            continue;
        }

        if (CheckOptionsBeforePhase(options, program, name)) {
            return false;
        }

        if (!phase->Apply(&context, &program)) {
            return false;
        }

        if (CheckOptionsAfterPhase(options, program, name)) {
            return false;
        }
    }

    return true;
}

static void CreateDebuggerEvaluationPlugin(checker::ETSChecker &checker, ArenaAllocator &allocator,
                                           parser::Program *program, const util::Options &options)
{
    // Sometimes evaluation mode might work without project context.
    // In this case, users might omit context files.
    if (options.IsDebuggerEval() && !options.GetDebuggerEvalPandaFiles().empty()) {
        auto *plugin = allocator.New<evaluate::ScopedDebugInfoPlugin>(program, &checker, options);
        checker.SetDebugInfoPlugin(plugin);
    }
}

using EmitCb = std::function<pandasm::Program *(public_lib::Context *)>;
using PhaseListGetter = std::function<std::vector<compiler::Phase *>(ScriptExtension)>;

[[maybe_unused]] static void MarkAsLowered(parser::Program &program)
{
    for (auto &[name, extPrograms] : program.ExternalSources()) {
        for (auto &extProgram : extPrograms) {
            if (!extProgram->IsASTLowered()) {
                extProgram->MarkASTAsLowered();
            }
        }
    }
}

static bool IsFuncInProgram(varbinder::FunctionScope *function, parser::Program *program)
{
    auto *parent = function->Node();
    for (; parent != nullptr && parent->Parent() != nullptr; parent = parent->Parent()) {
    }
    return program->Ast() == parent;
}

static ArenaMap<parser::Program *, ArenaSet<varbinder::FunctionScope *>> *InitSavedSignatures(
    public_lib::Context *context)
{
    auto *parserProgram = context->parserProgram;
    auto *varbinder = static_cast<varbinder::ETSBinder *>(parserProgram->VarBinder());
    auto savedSignatures =
        new ArenaMap<parser::Program *, ArenaSet<varbinder::FunctionScope *>>(context->Allocator()->Adapter());
    for (auto *projProg : parserProgram->ProjectSources()) {
        savedSignatures->emplace(projProg, context->Allocator()->Adapter());
        for (auto *signature : varbinder->GetProjectRecordTable().at(projProg)->Signatures()) {
            savedSignatures->at(projProg).insert(signature);
        }
    }
    return savedSignatures;
}

static void InitProjectProgramSignatures(public_lib::Context *context)
{
    auto *parserProgram = context->parserProgram;
    auto *varbinder = static_cast<varbinder::ETSBinder *>(parserProgram->VarBinder());
    auto &functions = varbinder->Functions();
    for (auto function : functions) {
        for (auto *projProg : parserProgram->ProjectSources()) {
            if (IsFuncInProgram(function, projProg)) {
                varbinder->GetProjectRecordTable().at(projProg)->Signatures().insert(function);
            }
        }
    }
}

static void EmitMultiOutput(CompilerImpl *compilerImpl, public_lib::Context *context,
                            ArenaMap<parser::Program *, ArenaSet<varbinder::FunctionScope *>> *savedSignatures,
                            ArenaVector<varbinder::FunctionScope *> *savedFunctions)
{
    auto *parserProgram = context->parserProgram;
    auto *varbinder = static_cast<varbinder::ETSBinder *>(parserProgram->VarBinder());
    auto *globalRecordTable = varbinder->GetGlobalRecordTable();
    auto &functions = varbinder->Functions();
    functions.clear();
    for (auto *projProg : parserProgram->ProjectSources()) {
        parserProgram->SetAst(projProg->Ast());
        auto *projectRecordTable = varbinder->GetProjectRecordTable().at(projProg);
        globalRecordTable->CleanUp();
        globalRecordTable->CopyRecordTable(projectRecordTable);
        globalRecordTable->SetRecord(projectRecordTable->GetRecord());
        varbinder->GetRecordTable()->SetRecord(projectRecordTable->GetRecord());
        globalRecordTable->SetFlags(projectRecordTable->Flags());
        for (auto *func : *savedFunctions) {
            if (IsFuncInProgram(func, projProg)) {
                functions.emplace_back(func);
            }
        }
        globalRecordTable->Signatures().clear();
        for (auto *signature : savedSignatures->at(projProg)) {
            globalRecordTable->Signatures().insert(signature);
        }
        auto externalRecordTable = varbinder->GetExternalRecordTable();
        for (auto *extProjProg : parserProgram->ProjectSources()) {
            if (extProjProg == projProg) {
                continue;
            }
            auto *projExtRecordTable = varbinder->GetProjectRecordTable().at(extProjProg);
            varbinder->GetExternalRecordTable().insert({extProjProg, projExtRecordTable});
        }
        context->emitter->GenAnnotation();
        auto *program = compilerImpl->Emit(context);
        context->projectPrograms.emplace_back(program);
        context->emitter->SetProgram(new pandasm::Program());
        functions.clear();
        for (auto *extProjProg : parserProgram->ProjectSources()) {
            varbinder->GetExternalRecordTable().erase(extProjProg);
        }
    }
}

static pandasm::Program *EmitProgram(CompilerImpl *compilerImpl, public_lib::Context *context)
{
    if (context->compilingState != public_lib::CompilingState::MULTI_COMPILING) {
        context->emitter->GenAnnotation();
        return compilerImpl->Emit(context);
    }
    auto *parserProgram = context->parserProgram;
    auto *varbinder = static_cast<varbinder::ETSBinder *>(parserProgram->VarBinder());
    if (context->compilingOuput == public_lib::CompilingOutput::MULTI_OUTPUT) {
        auto savedSignatures = InitSavedSignatures(context);
        auto &functions = varbinder->Functions();
        auto savedFunctions = new ArenaVector<varbinder::FunctionScope *>(context->Allocator()->Adapter());
        for (auto function : functions) {
            savedFunctions->emplace_back(function);
        }
        InitProjectProgramSignatures(context);
        EmitMultiOutput(compilerImpl, context, savedSignatures, savedFunctions);
        delete savedFunctions;
        delete savedSignatures;
    } else {
        auto *globalRecordTable = varbinder->GetGlobalRecordTable();
        globalRecordTable->CleanUp();
        for (auto *projProg : parserProgram->ProjectSources()) {
            auto *projectRecordTable = varbinder->GetProjectRecordTable().at(projProg);
            globalRecordTable->CopyRecordTable(projectRecordTable);
        }
        context->emitter->GenAnnotation();
        auto *program = compilerImpl->Emit(context);
        context->projectPrograms.emplace_back(program);
    }
    return nullptr;
}

static bool ExecuteParsingAndCompiling(const CompilationUnit &unit, public_lib::Context *context)
{
    parser::Program *program = context->parserProgram;

    bool genStdLib = unit.options.GetCompilationMode() == CompilationMode::GEN_STD_LIB;
    auto &projectSourceFiles = program->ProjectSourceFiles();
    for (auto *cu : context->compilationUnits) {
        projectSourceFiles.emplace_back(cu->input);
    }
    context->parser->ParseScript(unit.input, genStdLib);

    if (!program->ProjectSources().empty()) {
        auto extSources = program->ExternalSources();
        for (auto *projProg : program->ProjectSources()) {
            projProg->SetFlag(parser::ProgramFlags::AST_FROM_PROJECT);
            ES2PANDA_ASSERT(projProg->ExternalSources().empty());
        }
    }

    //  We have to check the return status of 'RunVerifierAndPhase` and 'RunPhases` separately because there can
    //  be some internal errors (say, in Post-Conditional check) or terminate options (say in
    //  'CheckOptionsAfterPhase') that were not reported to the log.
    if (unit.ext == ScriptExtension::ETS) {
        if (!RunVerifierAndPhases(*context, *program)) {
            return false;
        }
    } else if (context->diagnosticEngine->IsAnyError()) {
        if (unit.options.IsDumpAst()) {
            std::cout << program->Dump() << std::endl;
        }
    } else if (!RunPhases(*context, *program)) {
        return false;
    }

    return !context->diagnosticEngine->IsAnyError();
}

template <typename Parser, typename VarBinder, typename Checker, typename Analyzer, typename AstCompiler,
          typename CodeGen, typename RegSpiller, typename FunctionEmitter, typename Emitter>
static pandasm::Program *Compile(const CompilationUnit &unit, CompilerImpl *compilerImpl,
                                 [[maybe_unused]] public_lib::Context *context)
{
    ir::DisableContextHistory();
    auto config = public_lib::ConfigImpl {};
    auto phaseManager = compiler::PhaseManager(context, unit.ext, context->allocator);
    context->config = &config;
    context->config->options = &unit.options;
    context->sourceFile = &unit.input;
    context->queue = compilerImpl->Queue();
    context->plugins = &compilerImpl->Plugins();
    auto program = parser::Program::NewProgram<VarBinder>(context->allocator, nullptr);
    auto parser =
        Parser(&program, unit.options, unit.diagnosticEngine, static_cast<parser::ParserStatus>(unit.rawParserStatus));
    context->parser = &parser;
    parser.SetContext(context);
    auto checker = Checker(context->allocator, unit.diagnosticEngine, context->allocator);
    context->parserProgram = &program;
    context->PushChecker(&checker);
    auto analyzer = Analyzer(&checker);
    checker.SetAnalyzer(&analyzer);
    context->PushAnalyzer(checker.GetAnalyzer());
    context->codeGenCb = MakeCompileJob<CodeGen, RegSpiller, FunctionEmitter, Emitter, AstCompiler>();
    context->diagnosticEngine = &unit.diagnosticEngine;
    context->phaseManager = &phaseManager;

    if constexpr (std::is_same_v<Checker, checker::ETSChecker>) {
        CreateDebuggerEvaluationPlugin(checker, *context->allocator, &program, unit.options);
    }
    auto emitter = Emitter(context);
    context->emitter = &emitter;
    auto *varbinder = program.VarBinder();
    varbinder->SetProgram(&program);
    varbinder->SetContext(context);
    context->GetChecker()->Initialize(varbinder);

    if (!ExecuteParsingAndCompiling(unit, context)) {
        return nullptr;
    }
    MarkAsLowered(program);
    return EmitProgram(compilerImpl, context);
}

pandasm::Program *CompilerImpl::Compile(const CompilationUnit &unit, public_lib::Context *context)
{
    switch (unit.ext) {
        case ScriptExtension::TS: {
            return compiler::Compile<parser::TSParser, varbinder::TSBinder, checker::TSChecker, checker::TSAnalyzer,
                                     compiler::JSCompiler, compiler::PandaGen, compiler::DynamicRegSpiller,
                                     compiler::JSFunctionEmitter, compiler::JSEmitter>(unit, this, context);
        }
        case ScriptExtension::AS: {
            return compiler::Compile<parser::ASParser, varbinder::ASBinder, checker::ASChecker, checker::TSAnalyzer,
                                     compiler::JSCompiler, compiler::PandaGen, compiler::DynamicRegSpiller,
                                     compiler::JSFunctionEmitter, compiler::JSEmitter>(unit, this, context);
        }
        case ScriptExtension::ETS: {
            return compiler::Compile<parser::ETSParser, varbinder::ETSBinder, checker::ETSChecker, checker::ETSAnalyzer,
                                     compiler::ETSCompiler, compiler::ETSGen, compiler::StaticRegSpiller,
                                     compiler::ETSFunctionEmitter, compiler::ETSEmitter>(unit, this, context);
        }
        case ScriptExtension::JS: {
            return compiler::Compile<parser::JSParser, varbinder::JSBinder, checker::JSChecker, checker::TSAnalyzer,
                                     compiler::JSCompiler, compiler::PandaGen, compiler::DynamicRegSpiller,
                                     compiler::JSFunctionEmitter, compiler::JSEmitter>(unit, this, context);
        }
        default: {
            ES2PANDA_UNREACHABLE();
            return nullptr;
        }
    }
}

void CompilerImpl::DumpAsm(const ark::pandasm::Program *prog)
{
    Emitter::DumpAsm(prog);
}

std::string CompilerImpl::GetPhasesList(const ScriptExtension ext)
{
    std::stringstream ss;
    auto phaseManager = compiler::PhaseManager(ext, nullptr);
    while (auto phase = phaseManager.NextPhase()) {
        ss << " " << phase->Name() << std::endl;
    }
    return ss.str();
}

}  // namespace ark::es2panda::compiler
