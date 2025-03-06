/**
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <ostream>
#include <string>
#include "util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 *
 *   es2panda_AstVerifier *(*CreateASTVerifier)(es2panda_Context *context);
 *   void (*ASTVerifierVerify)(es2panda_Context *context, es2panda_AstVerifier *classInstance, char *phaseName);
 *   void (*ASTVerifierIntroduceNewInvariants)(es2panda_Context *context, es2panda_AstVerifier *classInstance,
 *                                             char *phaseName);
 *   void (*ASTVerifierDumpMessagesConst)(es2panda_Context *context, es2panda_AstVerifier *classInstance);
 *   bool (*ASTVerifierTreatAsWarningConst)(es2panda_Context *context, es2panda_AstVerifier *classInstance
 *                                          Es2pandaEnum id);
 *   bool (*ASTVerifierTreatAsErrorConst)(es2panda_Context *context, es2panda_AstVerifier *classInstance,
 *                                        Es2pandaEnum id);
 *   bool (*ASTVerifierHasErrorsConst)(es2panda_Context *context, es2panda_AstVerifier *classInstance);
 *   bool (*ASTVerifierHasWarningsConst)(es2panda_Context *context, es2panda_AstVerifier *classInstance);
 *   es2panda_VerifierMessage *(*CreateCheckMessage)(es2panda_Context *context, char *cause, char *message,
 *                                                   size_t line);
 *   es2panda_ResolveResult *(*CreateResolveResult)(es2panda_Context *context, es2panda_Variable *v,
 *                                                  Es2pandaResolvedKind kind);
 *   es2panda_Variable *(*ResolveResultVariable)(es2panda_Context *context, es2panda_ResolveResult *classInstance);
 *   Es2pandaResolvedKind (*ResolveResultKind)(es2panda_Context *context, es2panda_ResolveResult *classInstance);
 *
 */
static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { \nlet a = 5;\n }");

static es2panda_AstNode *letStatement = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

static void FindLet(es2panda_AstNode *ast)
{
    if (!impl->IsVariableDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindLet);
        return;
    }
    letStatement = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!impl->IsMethodDefinition(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    auto scriptFunc = impl->MethodDefinitionFunction(ctx, ast);
    if (scriptFunc == nullptr ||
        std::string("main") != impl->IdentifierName(ctx, impl->ScriptFunctionId(ctx, scriptFunc))) {
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    mainScriptFunc = scriptFunc;
}

static bool VariableHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }

    std::string checkerPhaseName = std::string("CheckerPhase");
    auto *memForCheckerPhaseName = static_cast<char *>(impl->AllocMemory(context, checkerPhaseName.size() + 1, 1));
    std::copy_n(checkerPhaseName.c_str(), checkerPhaseName.size() + 1, memForCheckerPhaseName);

    std::string scopesPhaseName = std::string("ScopesInitPhase");
    auto *memForScopesPhaseName = static_cast<char *>(impl->AllocMemory(context, scopesPhaseName.size() + 1, 1));
    std::copy_n(scopesPhaseName.c_str(), scopesPhaseName.size() + 1, memForScopesPhaseName);

    auto verifier = impl->CreateASTVerifier(context, impl->ContextProgram(context));
    impl->ASTVerifierIntroduceNewInvariants(context, verifier, memForScopesPhaseName);
    impl->ASTVerifierVerify(context, verifier, memForScopesPhaseName);
    impl->ASTVerifierIntroduceNewInvariants(context, verifier, memForCheckerPhaseName);
    impl->ASTVerifierVerify(context, verifier, memForCheckerPhaseName);
    if (impl->ASTVerifierHasWarningsConst(context, verifier)) {
        Es2pandaEnum warningId = ENUM_NODE_HAS_PARENT;
        impl->ASTVerifierTreatAsWarningConst(context, verifier, warningId);
        std::cout << "dump Verifier Is Warning : " << std::endl;
    }

    auto funcNameStr = std::string("abc");
    char *cause = static_cast<char *>(impl->AllocMemory(ctx, funcNameStr.length() + 1, sizeof(char)));
    std::copy_n(funcNameStr.c_str(), funcNameStr.length() + 1, cause);
    std::cout << impl->CreateCheckMessage(context, cause, letStatement) << std::endl;

    es2panda_Variable *var = impl->AstNodeVariableConst(context, letStatement);
    es2panda_ResolveResult *result = impl->CreateResolveResult(
        context, var, Es2pandaResolvedKind::RESOLVED_KIND_PROPERTY);
    es2panda_Variable *resolveResult = impl->ResolveResultVariable(context, result);
    if (resolveResult != nullptr) {
        std::cout << "ResolveResultVariable successs" <<std::endl;
    } else {
        std::cout << "ResolveResultVariable failed" <<std::endl;
    }
    std::cout << impl->ResolveResultKind(context, result) <<std::endl;
    return true;
}

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return INVALID_ARGC_ERROR_CODE;
    }

    if (GetImpl() == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }
    impl = GetImpl();
    std::cout << "LOAD SUCCESS" << std::endl;
    const char **args = const_cast<const char **>(&(argv[1]));
    std::cout << args << std::endl;
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!VariableHandle(context)) {
        std::cerr << "FAILED TO execute on AfterBind phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    if (!VariableHandle(context)) {
        std::cerr << "FAILED TO execute on AfterCheck phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);
    impl->DestroyConfig(config);
    return 0;
}
// NOLINTEND
