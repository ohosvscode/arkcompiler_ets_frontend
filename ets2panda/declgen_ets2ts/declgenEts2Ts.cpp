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

#include "declgenEts2Ts.h"

#include <fstream>
#include "generated/diagnostic.h"
#include "ir/base/classProperty.h"
#include "ir/base/methodDefinition.h"
#include "ir/base/scriptFunction.h"
#include "ir/ets/etsImportDeclaration.h"
#include "ir/expressions/identifier.h"
#include "ir/expressions/literals/numberLiteral.h"
#include "ir/module/importSpecifier.h"
#include "ir/statements/blockStatement.h"
#include "ir/statements/classDeclaration.h"
#include "ir/ts/tsEnumMember.h"
#include "ir/ts/tsInterfaceBody.h"
#include "ir/ts/tsTypeAliasDeclaration.h"
#include "ir/ts/tsTypeParameter.h"

#define DEBUG_PRINT 0

namespace ark::es2panda::declgen_ets2ts {

static void DebugPrint([[maybe_unused]] const std::string &msg)
{
#if DEBUG_PRINT
    std::cerr << msg << std::endl;
#endif
}

void TSDeclGen::Generate()
{
    std::stringstream license;
    license << "/*\n";
    license << " * Copyright (c) 2023-2024 Huawei Device Co., Ltd.\n";
    license << " * Licensed under the Apache License, Version 2.0 (the \"License\");\n";
    license << " * you may not use this file except in compliance with the License.\n";
    license << " * You may obtain a copy of the License at\n";
    license << " *\n";
    license << " *     http://www.apache.org/licenses/LICENSE-2.0\n";
    license << " *\n";
    license << " * Unless required by applicable law or agreed to in writing, software\n";
    license << " * distributed under the License is distributed on an \"AS IS\" BASIS,\n";
    license << " * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.\n";
    license << " * See the License for the specific language governing permissions and\n";
    license << " * limitations under the License.\n";
    license << " */\n\n";
    OutDts(license.str());
    OutTs(license.str());
    std::stringstream versionInfo;
    versionInfo << "// use static\n";
    versionInfo << "\n";
    OutStaticDts(versionInfo.str());
    globalDesc_ =
        checker::ETSObjectType::NameToDescriptor(program_->GlobalClass()->TsType()->AsETSObjectType()->AssemblerName());
    OutTs("let ETSGLOBAL = (globalThis as any).Panda.getClass('", globalDesc_, "');");
    OutEndlTs(2U);

    for (auto *globalStatement : program_->Ast()->Statements()) {
        ResetState();
        if (globalStatement->IsETSImportDeclaration()) {
            GenImportDeclaration(globalStatement->AsETSImportDeclaration());
        } else if (globalStatement->IsTSEnumDeclaration()) {
            GenEnumDeclaration(globalStatement->AsTSEnumDeclaration());
        } else if (globalStatement->IsClassDeclaration()) {
            // The classes generated for enums starts with '#' but those are invalid names and
            // not requred for the ts code
            if (globalStatement->AsClassDeclaration()->Definition()->Ident()->Name().Mutf8().find('#') ==
                std::string::npos) {
                GenClassDeclaration(globalStatement->AsClassDeclaration());
            }
        } else if (globalStatement->IsTSInterfaceDeclaration()) {
            GenInterfaceDeclaration(globalStatement->AsTSInterfaceDeclaration());
        } else if (globalStatement->IsTSTypeAliasDeclaration()) {
            GenTypeAliasDeclaration(globalStatement->AsTSTypeAliasDeclaration());
        }
    }
}

template <class T, class CB>
void TSDeclGen::GenSeparated(const T &container, const CB &cb, const char *separator)
{
    if (container.empty()) {
        return;
    }

    cb(container[0]);
    for (std::size_t i = 1; i < container.size(); ++i) {
        OutDts(separator);
        OutStaticDts(separator);
        cb(container[i]);
    }
}

void TSDeclGen::LogError(const diagnostic::DiagnosticKind &kind, const util::DiagnosticMessageParams &params = {},
                         const lexer::SourcePosition &pos = lexer::SourcePosition())
{
    diagnosticEngine_.LogDiagnostic(kind, params, program_, pos);
}

void TSDeclGen::LogWarning(const diagnostic::DiagnosticKind &kind, const util::DiagnosticMessageParams &params = {},
                           const lexer::SourcePosition &pos = lexer::SourcePosition())
{
    ASSERT(kind.Type() == util::DiagnosticType::DECLGEN_ETS2TS_WARNING);
    LogError(kind, params, pos);
}

const ir::Identifier *TSDeclGen::GetKeyIdent(const ir::Expression *key)
{
    if (!key->IsIdentifier()) {
        LogError(diagnostic::IDENT_KEY_SUPPORT, {}, key->Start());
    }

    return key->AsIdentifier();
}

static char const *GetDebugTypeName(const checker::Type *checkerType)
{
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define TYPE_CHECKS(type_flag, typeName)                                                    \
    if (checkerType->Is##typeName()) {                                                      \
        /* CC-OFFNXT(G.PRE.05) The macro is used to generate a function. Return is needed*/ \
        return #typeName;                                                                   \
    }
    TYPE_MAPPING(TYPE_CHECKS)
#undef TYPE_CHECKS
    return "unknown type";
}

void TSDeclGen::GenType(const checker::Type *checkerType)
{
    DebugPrint("  GenType: ");
#if DEBUG_PRINT
    const auto var_name = checkerType->Variable() == nullptr ? "" : checkerType->Variable()->Name().Mutf8();
    DebugPrint(std::string("  Converting type: ") + GetDebugTypeName(checkerType) + " (" + var_name + ")");
#endif

    if (checkerType->HasTypeFlag(checker::TypeFlag::ETS_CONVERTIBLE_TO_NUMERIC)) {
        OutDts("number");
        OutStaticDts(checkerType->ToString());
        return;
    }
    if (checkerType->IsETSFunctionType()) {
        GenFunctionType(checkerType->AsETSFunctionType());
        return;
    }

    switch (checker::ETSChecker::ETSType(checkerType)) {
        case checker::TypeFlag::ETS_VOID:
        case checker::TypeFlag::ETS_NULL:
        case checker::TypeFlag::ETS_UNDEFINED:
        case checker::TypeFlag::ETS_BOOLEAN:
        case checker::TypeFlag::ETS_TYPE_PARAMETER:
        case checker::TypeFlag::ETS_NONNULLISH:
        case checker::TypeFlag::ETS_PARTIAL_TYPE_PARAMETER:
        case checker::TypeFlag::ETS_NEVER:
        case checker::TypeFlag::ETS_READONLY:
        case checker::TypeFlag::ETS_INT_ENUM:
            OutDts(checkerType->ToString());
            OutStaticDts(checkerType->ToString());
            return;
        case checker::TypeFlag::ETS_OBJECT:
        case checker::TypeFlag::ETS_DYNAMIC_TYPE:
            GenObjectType(checkerType->AsETSObjectType());
            return;
        case checker::TypeFlag::ETS_ARRAY:
            GenType(checkerType->AsETSArrayType()->ElementType());
            OutDts("[]");
            OutStaticDts("[]");
            return;
        case checker::TypeFlag::ETS_UNION:
            GenUnionType(checkerType->AsETSUnionType());
            return;
        default:
            LogError(diagnostic::UNSUPPORTED_TYPE, {GetDebugTypeName(checkerType)});
    }
}

void TSDeclGen::GenLiteral(const ir::Literal *literal)
{
    if (!literal->IsNumberLiteral()) {
        LogError(diagnostic::UNSUPPORTED_LITERAL_TYPE, {}, literal->Start());
    }

    const auto number = literal->AsNumberLiteral()->Number();
    if (number.IsInt()) {
        OutDts(std::to_string(number.GetInt()));
        OutStaticDts(std::to_string(number.GetInt()));
        return;
    }
    if (number.IsLong()) {
        OutDts(std::to_string(number.GetLong()));
        OutStaticDts(std::to_string(number.GetLong()));
        return;
    }
    if (number.IsFloat()) {
        OutDts(std::to_string(number.GetFloat()));
        OutStaticDts(std::to_string(number.GetFloat()));
        return;
    }
    if (number.IsDouble()) {
        OutDts(std::to_string(number.GetDouble()));
        OutStaticDts(std::to_string(number.GetDouble()));
        return;
    }

    LogError(diagnostic::UNEXPECTED_NUMBER_LITERAL_TYPE, {}, literal->Start());
}

void TSDeclGen::GenFunctionType(const checker::ETSFunctionType *etsFunctionType, const ir::MethodDefinition *methodDef)
{
    const bool isConstructor = methodDef != nullptr ? methodDef->IsConstructor() : false;
    const bool isSetter = methodDef != nullptr ? methodDef->Kind() == ir::MethodDefinitionKind::SET : false;
    // CC-OFFNXT(G.FMT.14-CPP) project code style
    const auto *sig = [this, methodDef, etsFunctionType]() -> const checker::Signature * {
        if (etsFunctionType->IsETSArrowType()) {
            return etsFunctionType->ArrowSignature();
        }
        if (methodDef != nullptr) {
            return methodDef->Function()->Signature();
        }
        if (etsFunctionType->CallSignatures().size() != 1) {
            const auto loc = methodDef != nullptr ? methodDef->Start() : lexer::SourcePosition();
            LogError(diagnostic::NOT_OVERLOAD_SUPPORT, {}, loc);
        }
        return etsFunctionType->CallSignatures()[0];
    }();

    if (sig->HasFunction()) {
        GenTypeParameters(sig->Function()->TypeParams());
    }
    OutDts("(");
    OutStaticDts("(");

    GenSeparated(sig->Params(), [this](varbinder::LocalVariable *param) {
        OutDts(param->Name());
        OutStaticDts(param->Name());
        const auto *paramType = param->TsType();

        if (param->HasFlag(varbinder::VariableFlags::OPTIONAL)) {
            OutDts("?");
            OutStaticDts("?");
        }
        OutDts(": ");
        OutStaticDts(": ");
        GenType(paramType);
    });

    const auto *sigInfo = sig->GetSignatureInfo();
    if (sigInfo->restVar != nullptr) {
        if (!sig->Params().empty()) {
            OutDts(", ");
            OutStaticDts(", ");
        }
        OutDts("...", sigInfo->restVar->Name().Mutf8(), ": ");
        OutStaticDts("...", sigInfo->restVar->Name().Mutf8(), ": ");
        GenType(sigInfo->restVar->TsType());
    }
    OutDts(")");
    OutStaticDts(")");

    if (!isSetter && !isConstructor) {
        OutDts(methodDef != nullptr ? ": " : " => ");
        OutStaticDts(methodDef != nullptr ? ": " : " => ");
        GenType(sig->ReturnType());
    }
}

void TSDeclGen::GenEnumType(const checker::ETSIntEnumType *enumType)
{
    for (auto *member : enumType->GetMembers()) {
        OutDts(INDENT);
        OutStaticDts(INDENT);
        if (!member->IsTSEnumMember()) {
            LogError(diagnostic::INCORRECT_ENUM_MEMBER, {}, member->Start());
        }

        const auto *enumMember = member->AsTSEnumMember();
        OutDts(GetKeyIdent(enumMember->Key())->Name().Mutf8());
        OutStaticDts(GetKeyIdent(enumMember->Key())->Name().Mutf8());
        const auto *init = enumMember->Init();
        if (init != nullptr) {
            OutDts(" = ");
            OutStaticDts(" = ");

            if (!init->IsLiteral()) {
                LogError(diagnostic::NOT_LITERAL_ENUM_INITIALIZER, {}, member->Start());
            }

            GenLiteral(init->AsLiteral());
        }

        OutDts(",");
        OutStaticDts(",");
        OutEndlDts();
        OutEndlStaticDts();
    }
}

void TSDeclGen::GenUnionType(const checker::ETSUnionType *unionType)
{
    GenSeparated(
        unionType->ConstituentTypes(), [this](checker::Type *arg) { GenType(arg); }, " | ");
}

void TSDeclGen::GenObjectType(const checker::ETSObjectType *objectType)
{
    if (objectType->IsETSStringType()) {
        OutDts("string");
        OutStaticDts("string");
        return;
    }
    if (objectType->IsETSUnboxableObject()) {
        // NOTE(ivagin): create precise builtin type
        OutDts("number");
        OutStaticDts(objectType->Name());
        return;
    }
    if (objectType->HasObjectFlag(checker::ETSObjectFlags::FUNCTIONAL)) {
        const auto *invoke = objectType->GetOwnProperty<checker::PropertyType::INSTANCE_METHOD>(
            checker::FUNCTIONAL_INTERFACE_INVOKE_METHOD_NAME);
        ES2PANDA_ASSERT(invoke && invoke->TsType() && invoke->TsType()->IsETSFunctionType());
        GenType(invoke->TsType());
        return;
    }
    if (objectType->HasObjectFlag(checker::ETSObjectFlags::DYNAMIC)) {
        OutDts("any");
        OutStaticDts("Object");
        return;
    }

    auto typeName = objectType->Name();
    if (typeName.Empty()) {
        LogWarning(diagnostic::EMPTY_TYPE_NAME);
        OutDts("any");
        OutStaticDts("Object");
    } else {
        objectArguments_.insert(typeName.Mutf8());
        OutDts(typeName);
        OutStaticDts(typeName);
    }

    const auto &typeArgs = objectType->TypeArguments();
    if (!typeArgs.empty()) {
        OutDts("<");
        OutStaticDts("<");
        GenSeparated(typeArgs, [this](checker::Type *arg) { GenType(arg); });
        OutDts(">");
        OutStaticDts(">");
    }
}

void TSDeclGen::GenTypeParameters(const ir::TSTypeParameterDeclaration *typeParams)
{
    if (typeParams != nullptr) {
        OutDts("<");
        OutStaticDts("<");
        GenSeparated(typeParams->Params(), [this](ir::TSTypeParameter *param) {
            OutDts(param->Name()->Name());
            OutStaticDts(param->Name()->Name());
            auto *constraint = param->Constraint();
            if (constraint != nullptr) {
                OutDts(" extends ");
                OutStaticDts(" extends ");
                GenType(constraint->GetType(checker_));
            }
        });
        OutDts(">");
        OutStaticDts(">");
    }
}

void TSDeclGen::GenExport(const ir::Identifier *symbol)
{
    const auto symbolName = symbol->Name().Mutf8();
    OutDts("export {", symbolName, "};");
    OutStaticDts("export {", symbolName, "};");
    OutEndlDts();
    OutEndlStaticDts();
    if (!symbol->Parent()->IsTSTypeAliasDeclaration() && !symbol->Parent()->IsTSInterfaceDeclaration()) {
        OutDts("exports.", symbolName, " = ", symbolName, ";");
        OutStaticDts("exports.", symbolName, " = ", symbolName, ";");
    }
    OutEndlDts();
    OutEndlStaticDts();
}

void TSDeclGen::GenExport(const ir::Identifier *symbol, const std::string &alias)
{
    const auto symbolName = symbol->Name().Mutf8();
    OutDts("export {", symbolName, " as ", alias, "};");
    OutStaticDts("export {", symbolName, " as ", alias, "};");
    OutEndlDts();
    OutEndlStaticDts();
    if (!symbol->Parent()->IsTSTypeAliasDeclaration() && !symbol->Parent()->IsTSInterfaceDeclaration()) {
        OutDts("exports.", alias, " = ", symbolName, ";");
        OutStaticDts("exports.", alias, " = ", symbolName, ";");
    }
    OutEndlDts();
    OutEndlStaticDts();
}

void TSDeclGen::GenDefaultExport(const ir::Identifier *symbol)
{
    const auto symbolName = symbol->Name().Mutf8();
    OutDts("export default ", symbolName, ";");
    OutStaticDts("export default ", symbolName, ";");
    OutEndlDts();
    OutEndlStaticDts();
    if (!symbol->Parent()->IsTSTypeAliasDeclaration() && !symbol->Parent()->IsTSInterfaceDeclaration()) {
        OutDts("exports.default = ", symbolName, ";");
        OutStaticDts("exports.default = ", symbolName, ";");
    }
    OutEndlDts();
    OutEndlStaticDts();
}

bool TSDeclGen::ShouldEmitDeclarationSymbol(const ir::Identifier *symbol)
{
    if (declgenOptions_.exportAll) {
        return true;
    }
    if (objectArguments_.find(symbol->Name().Mutf8()) != objectArguments_.end()) {
        return true;
    }
    if (symbol->Parent()->IsExported() || symbol->Parent()->IsExportedType() || symbol->Parent()->IsDefaultExported()) {
        return true;
    }

    return false;
}

template <class T>
void TSDeclGen::GenModifier(const T *node)
{
    if (state_.inInterface) {
        return;
    }

    if (node->IsPrivate()) {
        OutDts("private ");
        OutStaticDts("private ");
    }
    if (node->IsProtected()) {
        OutDts("protected ");
        OutStaticDts("protected ");
    }
    if (node->IsPublic()) {
        OutDts("public ");
        OutStaticDts("public ");
    }
    if (node->IsReadonly()) {
        OutDts("readonly ");
        OutStaticDts("readonly ");
    }
    if (node->IsStatic()) {
        OutDts("static ");
        OutStaticDts("static ");
    }
}

void TSDeclGen::GenImportDeclaration(const ir::ETSImportDeclaration *importDeclaration)
{
    DebugPrint("GenImportDeclaration");
    if (importDeclaration->IsPureDynamic()) {
        return;
    }

    const auto &specifiers = importDeclaration->Specifiers();
    OutDts("import { ");
    OutStaticDts("import { ");
    GenSeparated(specifiers, [this, &importDeclaration](ir::AstNode *specifier) {
        if (!specifier->IsImportSpecifier()) {
            LogError(diagnostic::IMPORT_SPECIFIERS_SUPPORT, {}, importDeclaration->Start());
        }

        const auto local = specifier->AsImportSpecifier()->Local()->Name();
        const auto imported = specifier->AsImportSpecifier()->Imported()->Name();
        OutDts(local);
        OutStaticDts(local);
        if (local != imported) {
            LogError(diagnostic::UNSUPPORTED_LOCAL_BINDINGS, {}, importDeclaration->Start());
        }
    });

    auto source = importDeclaration->Source()->Str().Mutf8();
    OutDts(" } from \"", source, "\";");
    OutStaticDts(" } from \"", source, "\";");
    OutEndlDts();
    OutEndlStaticDts();
}

void TSDeclGen::GenTypeAliasDeclaration(const ir::TSTypeAliasDeclaration *typeAlias)
{
    const auto name = typeAlias->Id()->Name().Mutf8();
    DebugPrint("GenTypeAliasDeclaration: " + name);
    if (!ShouldEmitDeclarationSymbol(typeAlias->Id())) {
        return;
    }
    const auto *aliasedType = typeAlias->TypeAnnotation()->GetType(checker_);
    OutDts("export type ", name, " = ");
    OutStaticDts("export type ", name, " = ");
    GenType(aliasedType);
    OutDts(";");
    OutStaticDts(";");
    OutEndlDts();
    OutEndlStaticDts();
}

void TSDeclGen::GenEnumDeclaration(const ir::TSEnumDeclaration *enumDecl)
{
    const auto enumIdent = GetKeyIdent(enumDecl->Key());
    const auto enumName = enumIdent->Name().Mutf8();
    DebugPrint("GenEnumDeclaration: " + enumName);
    if (!ShouldEmitDeclarationSymbol(enumIdent)) {
        return;
    }
    OutDts("export declare enum ", enumName, " {");
    OutStaticDts("export declare enum ", enumName, " {");
    OutEndlDts();
    OutEndlStaticDts();

    ES2PANDA_ASSERT(enumDecl->TsType()->IsETSIntEnumType());
    GenEnumType(enumDecl->TsType()->AsETSIntEnumType());

    OutDts("}");
    OutStaticDts("}");
    OutEndlDts();
    OutEndlStaticDts();
}

void TSDeclGen::GenInterfaceDeclaration(const ir::TSInterfaceDeclaration *interfaceDecl)
{
    state_.inInterface = true;
    const auto interfaceName = interfaceDecl->Id()->Name().Mutf8();
    DebugPrint("GenInterfaceDeclaration: " + interfaceName);
    if (interfaceName.find("$partial") != std::string::npos) {
        return;
    }
    if (!ShouldEmitDeclarationSymbol(interfaceDecl->Id())) {
        return;
    }
    OutDts("export declare interface ", interfaceName);
    OutStaticDts("export declare interface ", interfaceName);

    GenTypeParameters(interfaceDecl->TypeParams());

    OutDts(" {");
    OutStaticDts(" {");
    OutEndlDts();
    OutEndlStaticDts();

    for (auto *prop : interfaceDecl->Body()->Body()) {
        if (prop->IsMethodDefinition()) {
            GenMethodDeclaration(prop->AsMethodDefinition(), false);
            for (const auto *methodDef : prop->AsMethodDefinition()->Overloads()) {
                GenMethodDeclaration(methodDef, false);
            }
        }
        if (prop->IsClassProperty()) {
            GenPropDeclaration(prop->AsClassProperty());
        }
    }

    OutDts("}");
    OutStaticDts("}");
    OutEndlDts(2U);
}

void TSDeclGen::PrepareClassDeclaration(const ir::ClassDefinition *classDef)
{
    std::string classDescriptor = "L" + classDef->InternalName().Mutf8() + ";";
    std::replace(classDescriptor.begin(), classDescriptor.end(), '.', '/');
    state_.currentClassDescriptor = classDescriptor;
    state_.inGlobalClass = classDef->IsGlobal();
}

bool TSDeclGen::ShouldSkipClassDeclaration(const std::string_view &className) const
{
    return className == compiler::Signatures::DYNAMIC_MODULE_CLASS || className == compiler::Signatures::JSNEW_CLASS ||
           className == compiler::Signatures::JSCALL_CLASS || (className.find("$partial") != std::string::npos);
}

void TSDeclGen::HandleClassDeclarationTypeInfo(const ir::ClassDefinition *classDef, const std::string_view &className)
{
    if (!ShouldEmitDeclarationSymbol(classDef->Ident())) {
        return;
    }
    OutDts("export declare class ", className);
    OutStaticDts("export declare class ", className);
    GenTypeParameters(classDef->TypeParams());

    const auto *super = classDef->Super();
    state_.super = super;
    if (super != nullptr) {
        OutDts(" extends ");
        OutStaticDts(" extends ");
        GenType(super->TsType());
    }

    const auto &interfaces = classDef->TsType()->AsETSObjectType()->Interfaces();
    if (!interfaces.empty()) {
        OutDts(" implements ");
        OutStaticDts(" implements ");
        ES2PANDA_ASSERT(classDef->TsType()->IsETSObjectType());
        GenSeparated(interfaces, [this](checker::ETSObjectType *interface) { GenType(interface); });
    }

    OutDts(" {");
    OutStaticDts(" {");
    OutEndlDts();
    OutEndlStaticDts();
}

void TSDeclGen::ProcessClassBody(const ir::ClassDefinition *classDef, const bool isInGlobalClass)
{
    for (const auto *prop : classDef->Body()) {
        if (prop->IsMethodDefinition()) {
            GenMethodDeclaration(prop->AsMethodDefinition(), isInGlobalClass);
            for (const auto *methodDef : prop->AsMethodDefinition()->Overloads()) {
                GenMethodDeclaration(methodDef, isInGlobalClass);
            }
        } else if (prop->IsClassProperty()) {
            GenPropDeclaration(prop->AsClassProperty());
        }
    }
}

void TSDeclGen::GenClassDeclaration(const ir::ClassDeclaration *classDecl)
{
    const auto *classDef = classDecl->Definition();
    PrepareClassDeclaration(classDef);
    const auto className = classDef->Ident()->Name().Mutf8();

    DebugPrint("GenClassDeclaration: " + className);
    if (ShouldSkipClassDeclaration(className)) {
        return;
    }
    if (state_.inGlobalClass) {
        ProcessClassBody(classDef, true);
    }
    if (!state_.inGlobalClass && ShouldEmitDeclarationSymbol(classDef->Ident())) {
        HandleClassDeclarationTypeInfo(classDef, className);
        ProcessClassBody(classDef, false);
        OutDts("}");
        OutStaticDts("}");
        OutEndlDts(2U);
        if (classDef->Parent()->IsDefaultExported()) {
            OutTs("const ", className, " = (globalThis as any).Panda.getClass('", state_.currentClassDescriptor, "');");
            OutEndlTs();
            OutTs("export default ", className, ";");
            OutEndlTs();
        } else {
            OutTs("export const ", className, " = (globalThis as any).Panda.getClass('", state_.currentClassDescriptor,
                  "');");
            OutEndlTs();
        }
    }
}

void TSDeclGen::GenMethodDeclaration(const ir::MethodDefinition *methodDef, const bool isInGlobalClass)
{
    const auto methodIdent = GetKeyIdent(methodDef->Key());
    const auto methodName = methodIdent->Name().Mutf8();
    if (methodName.find('#') != std::string::npos) {
        return;
    }
    if (state_.inGlobalClass && methodName == compiler::Signatures::INIT_METHOD) {
        OutTs("ETSGLOBAL.", methodName, "();");
        OutEndlTs();
        return;
    }
    if (state_.inGlobalClass) {
        if (methodIdent->Parent()->IsDefaultExported()) {
            OutTs("const ", methodName, " = (globalThis as any).Panda.getFunction('", state_.currentClassDescriptor,
                  "', '", methodName, "');");
            OutEndlTs();
            OutTs("export default ", methodName, ";");
            OutEndlTs();
        } else {
            OutTs("export const ", methodName, " = (globalThis as any).Panda.getFunction('",
                  state_.currentClassDescriptor, "', '", methodName, "');");
            OutEndlTs();
        }
    }
    if (isInGlobalClass && !ShouldEmitDeclarationSymbol(methodIdent)) {
        return;
    }
    if (state_.inGlobalClass) {
        OutDts("export declare function ");
        OutStaticDts("export declare function ");
    } else {
        OutDts(INDENT);
        OutStaticDts(INDENT);
        GenModifier(methodDef);
    }

    if (methodDef->Kind() == ir::MethodDefinitionKind::GET) {
        OutDts("get ");
        OutStaticDts("get ");
    }
    if (methodDef->Kind() == ir::MethodDefinitionKind::SET) {
        OutDts("set ");
        OutStaticDts("set ");
    }

    DebugPrint("  GenMethodDeclaration: " + methodName);
    OutDts(methodName);
    OutStaticDts(methodName);

    if (methodDef->TsType() == nullptr) {
        LogWarning(diagnostic::UNTYPED_METHOD, {methodName}, methodIdent->Start());
        OutDts("any");
        OutStaticDts("Object");
    } else {
        GenFunctionType(methodDef->TsType()->AsETSFunctionType(), methodDef);
    }

    OutDts(";");
    OutStaticDts(";");
    OutEndlDts();
    OutEndlStaticDts();
}

void TSDeclGen::GenPropDeclaration(const ir::ClassProperty *classProp)
{
    if (state_.inGlobalClass) {
        GenGlobalVarDeclaration(classProp);
        return;
    }

    const auto propName = GetKeyIdent(classProp->Key())->Name().Mutf8();
    DebugPrint("  GenPropDeclaration: " + propName);

    OutDts(INDENT);
    OutStaticDts(INDENT);
    GenModifier(classProp);
    OutDts(propName);
    OutStaticDts(propName);

    OutDts(": ");
    OutStaticDts(": ");
    GenType(classProp->TsType());
    OutDts(";");
    OutStaticDts(";");
    OutEndlDts();
    OutEndlStaticDts();
}

void TSDeclGen::GenGlobalVarDeclaration(const ir::ClassProperty *globalVar)
{
    if (!globalVar->IsExported() && !globalVar->IsDefaultExported()) {
        return;
    }

    const auto symbol = GetKeyIdent(globalVar->Key());
    const auto varName = symbol->Name().Mutf8();
    DebugPrint("GenGlobalVarDeclaration: " + varName);
    if (!globalVar->IsConst()) {
        OutDts("export declare let ", varName, ": ");
        OutStaticDts("export declare let ", varName, ": ");
        GenType(globalVar->TsType());
        OutDts(";");
        OutStaticDts(";");
        OutEndlDts();
        OutEndlStaticDts();

        if (globalVar->IsDefaultExported()) {
            OutTs("let ", varName, " = (globalThis as any).Panda.getClass('", globalDesc_, "').", varName, ";");
            OutEndlTs();
            OutTs("export default ", varName, ";");
            OutEndlTs();
        }
        OutTs("export let ", varName, " = (globalThis as any).Panda.getClass('", globalDesc_, "').", varName, ";");
        OutEndlTs();
        return;
    }

    OutDts("export declare const ", varName, ": ");
    OutStaticDts("export declare const ", varName, ": ");
    GenType(globalVar->TsType());
    OutDts(";");
    OutStaticDts(";");
    OutEndlDts();
    OutEndlStaticDts();

    OutTs("export const ", varName, " = (globalThis as any).Panda.getClass('", globalDesc_, "').", varName, ";");
    OutEndlTs();
}

bool GenerateTsDeclarations(checker::ETSChecker *checker, const ark::es2panda::parser::Program *program,
                            const util::Options *options, const DeclgenOptions &declgenOptions)
{
    TSDeclGen declBuilder(checker, program);
    declBuilder.SetDeclgenOptions(declgenOptions);
    declBuilder.Generate();

    std::string outDtsPath;
    if (declBuilder.GetDeclgenOptions().outputDts.empty()) {
        outDtsPath = ark::os::RemoveExtension(util::BaseName(options->SourceFileName())).append(".d.ets");
    } else {
        outDtsPath = declBuilder.GetDeclgenOptions().outputDts;
    }

    std::ofstream outDtsStream(outDtsPath);
    if (outDtsStream.fail()) {
        checker->DiagnosticEngine().LogFatalError(util::DiagnosticMessageParams {"Failed to open file: ", outDtsPath});
        return false;
    }

    outDtsStream << declBuilder.GetDtsOutput();
    outDtsStream.close();

    std::string outStaticDtsPath;
    if (declBuilder.GetDeclgenOptions().outputStaticDts.empty()) {
        outStaticDtsPath = ark::os::RemoveExtension(util::BaseName(options->SourceFileName())).append(".d.ets");
        outStaticDtsPath = "static_decl/" + outStaticDtsPath;
        fs::create_directories("static_decl");
    } else {
        outStaticDtsPath = declBuilder.GetDeclgenOptions().outputStaticDts;
    }

    if (outStaticDtsPath == outDtsPath) {
        checker->DiagnosticEngine().LogFatalError(util::DiagnosticMessageParams {"Declaration file path conflict, Static Declaration file path:", outStaticDtsPath, " Non Static Declaration file path:", outDtsPath});
        return false;
    }

    std::ofstream outStaticDtsStream(outStaticDtsPath);
    if (outStaticDtsStream.fail()) {
        checker->DiagnosticEngine().LogFatalError(util::DiagnosticMessageParams {"Failed to open file: ", outStaticDtsPath});
        return false;
    }

    outStaticDtsStream << declBuilder.GetStaticDtsOutput();
    outStaticDtsStream.close();

    std::string outTsPath;
    if (declBuilder.GetDeclgenOptions().outputTs.empty()) {
        outTsPath = ark::os::RemoveExtension(util::BaseName(options->SourceFileName())).append(".ets");
    } else {
        outTsPath = declBuilder.GetDeclgenOptions().outputTs;
    }
    std::ofstream outTsStream(outTsPath);
    if (outTsStream.fail()) {
        std::cerr << "Failed to open file: " << outTsPath << std::endl;
        return false;
    }

    outTsStream << declBuilder.GetTsOutput();
    outTsStream.close();

    return true;
}
}  // namespace ark::es2panda::declgen_ets2ts
