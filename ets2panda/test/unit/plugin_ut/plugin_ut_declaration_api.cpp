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
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 *   Es2pandaDeclType (*DeclTypeConst)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   const char *(*DeclNameConst)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   es2panda_AstNode *(*DeclNode)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   const es2panda_AstNode *(*DeclNodeConst)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   void (*DeclBindNode)(es2panda_Context *context, es2panda_Declaration *classInstance, es2panda_AstNode *node);
 *   bool (*DeclIsLetOrConstDeclConst)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   es2panda_Declaration *(*CreateAnnotationDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateAnnotationUsageVarbinder)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateConstDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateConstDecl1)(es2panda_Context *context, char *name, es2panda_AstNode *declNode);
 *   es2panda_Declaration *(*CreateEnumDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateEnumLiteralDecl)(es2panda_Context *context, char *name, bool isConst);
 *   bool (*EnumLiteralDeclIsConstConst)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   es2panda_Declaration *(*CreateInterfaceDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateInterfaceDecl1)(es2panda_Context *context, char *name, es2panda_AstNode *declNode);
 *   es2panda_Declaration *(*CreateClassDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateClassDecl1)(es2panda_Context *context, char *name, es2panda_AstNode *node);
 *   es2panda_Declaration *(*CreateFunctionDecl)(es2panda_Context *context, char *name, es2panda_AstNode *node);
 *   es2panda_Declaration *(*CreateTypeParameterDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreatePropertyDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateMethodDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateTypeAliasDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateTypeAliasDecl1)(es2panda_Context *context, char *name, es2panda_AstNode *node);
 *   es2panda_Declaration *(*CreateNameSpaceDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateVarDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateLetDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateLetDecl1)(es2panda_Context *context, char *name, es2panda_AstNode *declNode);
 *   es2panda_Declaration *(*CreateLabelDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateLabelDecl1)(es2panda_Context *context, char *name, es2panda_AstNode *declNode);
 *   es2panda_Declaration *(*CreateReadonlyDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateParameterDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateImportDecl)(es2panda_Context *context, char *importName, char *localName);
 *   es2panda_Declaration *(*CreateExportDecl)(es2panda_Context *context, char *exportName, char *localName);
 *   es2panda_Declaration *(*CreateExportDecl1)(es2panda_Context *context,
 *                                              char *exportName, char *localName, es2panda_AstNode *node);
 *   const char *(*ImportDeclImportNameConst)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   const char *(*ImportDeclLocalNameConst)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   const char *(*ExportDeclExportNameConst)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   const char *(*ExportDeclLocalNameConst)(es2panda_Context *context, es2panda_Declaration *classInstance);
 *   bool (*AstNodeIsExportedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*AstNodeIsConstConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*IsVariableDeclaration)(es2panda_AstNode *ast);
 *   bool (*IsClassDefinition)(es2panda_AstNode *ast);
 *   bool (*IsTSInterfaceDeclaration)(es2panda_AstNode *ast);
 *   bool (*IsImportDeclaration)(es2panda_AstNode *ast);
 *   bool (*IsTSEnumDeclaration)(es2panda_AstNode *ast);
 *   bool (*IsTSTypeAliasDeclaration)(es2panda_AstNode *ast);
 *   bool (*IsMethodDefinition)(es2panda_AstNode *ast);
 *   bool (*IsLabelledStatement)(es2panda_AstNode *ast);
 *   bool (*IsAnnotationDeclaration)(es2panda_AstNode *ast);
 *   bool (*IsAnnotationUsage)(es2panda_AstNode *ast);
 */

static es2panda_Impl *g_impl = nullptr;

static es2panda_Context *ctx = nullptr;
static std::string source = R"(
import {foo} from "../plugin/export.sts"

type StrOrNum = string | number;
const num = 9;

class A { }

interface IPerson { }

enum Day {
    SUNDAY
}

loop1: for (let i = 0; i < 5; i++) {
    if (i === 1) {
        continue loop1;
    }
}

export function EXfoo() : int {
    return 2;
}

function main() {
    let a = 5;
}
)";

es2panda_AstNode *letStatement = nullptr;
es2panda_AstNode *importStat = nullptr;
es2panda_AstNode *constStat = nullptr;
es2panda_AstNode *labelStat = nullptr;

es2panda_AstNode *classDef = nullptr;
es2panda_AstNode *interfaceDef = nullptr;
es2panda_AstNode *enumDef = nullptr;
es2panda_AstNode *typeAliasDef = nullptr;
es2panda_AstNode *mainFuncDef = nullptr;
es2panda_AstNode *exportDef = nullptr;
es2panda_AstNode *annotationDef = nullptr;
es2panda_AstNode *annotationUsageDef = nullptr;
es2panda_AstNode *readonlyDef = nullptr;

es2panda_Declaration *decl = nullptr;

static void FindLetDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindLetDef);
        return;
    }
    letStatement = ast;
}

static void FindClassDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsClassDefinition(ast) ||
        std::string("A") != g_impl->IdentifierName(ctx, g_impl->ClassDefinitionIdent(ctx, ast))) {
        g_impl->AstNodeIterateConst(ctx, ast, FindClassDef);
        return;
    }
    classDef = ast;
}

static void FindInterfaceDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSInterfaceDeclaration(ast) ||
        std::string("IPerson") != g_impl->IdentifierName(ctx, g_impl->TSInterfaceDeclarationId(ctx, ast))) {
        g_impl->AstNodeIterateConst(ctx, ast, FindInterfaceDef);
        return;
    }
    interfaceDef = ast;
}

static void FindImportStat(es2panda_AstNode *ast)
{
    if (!g_impl->IsImportDeclaration(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindImportStat);
        return;
    }
    importStat = ast;
}

static void FindEnumStat(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSEnumDeclaration(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindEnumStat);
        return;
    }
    enumDef = ast;
}

static void FindTypeAliasStat(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSTypeAliasDeclaration(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindTypeAliasStat);
        return;
    }
    typeAliasDef = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsMethodDefinition(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    auto scriptFunc = g_impl->MethodDefinitionFunction(ctx, ast);
    if (scriptFunc == nullptr ||
        std::string("main") != g_impl->IdentifierName(ctx, g_impl->ScriptFunctionId(ctx, scriptFunc))) {
        return;
    }
    mainFuncDef = scriptFunc;
}

static void FindConstDef(es2panda_AstNode *ast)
{
    if (!g_impl->AstNodeIsConstConst(ctx, ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindConstDef);
        return;
    }
    constStat = ast;
}

static void FindLabelDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsLabelledStatement(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindLabelDef);
        return;
    }
    labelStat = ast;
}

static void FindExportDef(es2panda_AstNode *ast)
{
    if (!g_impl->AstNodeIsExportedConst(ctx, ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindExportDef);
        return;
    }
    exportDef = ast;
}

static void FindAnnotationDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsAnnotationDeclaration(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindAnnotationDef);
        return;
    }
    annotationDef = ast;
}

static void FindAnnotationUsageDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsAnnotationUsage(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindAnnotationUsageDef);
        return;
    }
    annotationUsageDef = ast;
}

static void FindReadonlyDef(es2panda_AstNode *ast)
{
    if (!g_impl->AstNodeIsReadonlyConst(ctx, ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindReadonlyDef);
        return;
    }
    readonlyDef = ast;
}

/*
 *  Test creating annotation
 */
static bool AnnotationTest()
{
    decl = g_impl->CreateAnnotationDecl(ctx, const_cast<char *>("CreateAnnotationDecl"));
    PointerIsNullReturnFalse(decl);

    decl = g_impl->CreateAnnotationUsageVarbinder(ctx, const_cast<char *>("CreateAnnotationUsageVarbinder"));
    PointerIsNullReturnFalse(decl);

    return true;
}

/*
 *  Test creating const declaration
 */
static bool ConstTest()
{
    decl = g_impl->CreateConstDecl(ctx, const_cast<char *>("CreateConstDecl"));
    PointerIsNullReturnFalse(decl);

    if (annotationDef) {
        decl = g_impl->CreateConstDecl1(ctx, const_cast<char *>("CreateConstDecl1"), annotationDef);
        PointerIsNullReturnFalse(decl);
    }

    std::cout << "Decl is Const first: " << g_impl->DeclIsLetOrConstDeclConst(ctx, decl) << std::endl;
    return true;
}

/*
 *  Test creating enumeration
 */
static bool EnumTest()
{
    decl = g_impl->CreateEnumDecl(ctx, const_cast<char *>("CreateEnumDecl"));
    PointerIsNullReturnFalse(decl);

    decl = g_impl->CreateEnumLiteralDecl(ctx, const_cast<char *>("CreateEnumLiteralDecl"), true);
    PointerIsNullReturnFalse(decl);
    std::cout << g_impl->EnumLiteralDeclIsConstConst(ctx, decl) << std::endl;

    return true;
}

/*
 *  Test creating interface
 */
static bool InterfaceTest()
{
    decl = g_impl->CreateInterfaceDecl(ctx, const_cast<char *>("CreateInterfaceDecl"));
    PointerIsNullReturnFalse(decl);

    if (interfaceDef) {
        decl = g_impl->CreateInterfaceDecl1(ctx, const_cast<char *>("CreateInterfaceDecl1"), interfaceDef);
        PointerIsNullReturnFalse(decl);
    }

    return true;
}

/*
 *  Test creating class declaration
 */
static bool ClassTest()
{
    decl = g_impl->CreateClassDecl(ctx, const_cast<char *>("CreateClassDecl"));
    PointerIsNullReturnFalse(decl);

    if (classDef) {
        decl = g_impl->CreateClassDecl1(ctx, const_cast<char *>("CreateClassDecl1"), classDef);
        PointerIsNullReturnFalse(decl);
    }

    return true;
}

/*
 *  Test creating method property declaration
 */
static bool MethodPropertyTest()
{
    decl = g_impl->CreatePropertyDecl(ctx, const_cast<char *>("CreatePropertyDecl"));
    PointerIsNullReturnFalse(decl);

    decl = g_impl->CreateMethodDecl(ctx, const_cast<char *>("CreateMethodDecl"));
    PointerIsNullReturnFalse(decl);

    if (mainFuncDef) {
        decl = g_impl->CreateFunctionDecl(ctx, const_cast<char *>("CreateFunctionDecl"), mainFuncDef);
        PointerIsNullReturnFalse(decl);
    }

    return true;
}

/*
 *  Test creating type parameter declaration
 */
static bool TypeTest()
{
    decl = g_impl->CreateTypeParameterDecl(ctx, const_cast<char *>("CreateTypeParameterDecl"));
    PointerIsNullReturnFalse(decl);

    decl = g_impl->CreateTypeAliasDecl(ctx, const_cast<char *>("CreateTypeAliasDecl"));
    PointerIsNullReturnFalse(decl);

    if (typeAliasDef) {
        decl = g_impl->CreateTypeAliasDecl1(ctx, const_cast<char *>("CreateTypeAliasDecl1"), typeAliasDef);
        PointerIsNullReturnFalse(decl);
    }

    return true;
}

/*
 *  Test creating namespace, variable and let declaration
 */
static bool LetVarTest()
{
    decl = g_impl->CreateNameSpaceDecl(ctx, const_cast<char *>("CreateNameSpaceDecl"));
    PointerIsNullReturnFalse(decl);

    decl = g_impl->CreateVarDecl(ctx, const_cast<char *>("CreateVarDecl"));
    PointerIsNullReturnFalse(decl);

    decl = g_impl->CreateLetDecl(ctx, const_cast<char *>("CreateLetDecl"));
    PointerIsNullReturnFalse(decl);

    if (letStatement) {
        decl = g_impl->CreateLetDecl1(ctx, const_cast<char *>("CreateLetDecl1"), letStatement);
        PointerIsNullReturnFalse(decl);
    }

    g_impl->DeclBindNode(ctx, decl, letStatement);
    if (!g_impl->DeclNode(ctx, decl)) {
        std::cout << "DeclNode execution failed" << std::endl;
        return false;
    }

    if (!g_impl->DeclNodeConst(ctx, decl)) {
        std::cout << "DeclNodeConst execution failed" << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test creating label declaration
 */
static bool LabelTest()
{
    decl = g_impl->CreateLabelDecl(ctx, const_cast<char *>("CreateLabelDecl"));
    PointerIsNullReturnFalse(decl);

    if (labelStat) {
        decl = g_impl->CreateLabelDecl1(ctx, const_cast<char *>("CreateLabelDecl1"), labelStat);
        PointerIsNullReturnFalse(decl);
    }

    return true;
}

/*
 *  Test creating readonly parameter declaration
 */
static bool ReadonlyParameterTest()
{
    decl = g_impl->CreateReadonlyDecl(ctx, const_cast<char *>("CreateReadonlyDecl"));
    PointerIsNullReturnFalse(decl);

    decl = g_impl->CreateParameterDecl(ctx, const_cast<char *>("CreateParameterDecl"));
    PointerIsNullReturnFalse(decl);

    return true;
}

/*
 *  Test creating import and export declaration
 */
static bool ImportExportTest()
{
    decl = g_impl->CreateImportDecl(ctx, const_cast<char *>("CreateImportDecl"), const_cast<char *>("ImportLocalName"));
    PointerIsNullReturnFalse(decl);
    std::cout << g_impl->ImportDeclImportNameConst(ctx, decl) << std::endl;
    std::cout << g_impl->ImportDeclLocalNameConst(ctx, decl) << std::endl;

    decl = g_impl->CreateExportDecl(ctx, const_cast<char *>("CreateExportDecl"), const_cast<char *>("ExportLocalName"));
    PointerIsNullReturnFalse(decl);
    std::cout << g_impl->ExportDeclExportNameConst(ctx, decl) << std::endl;
    std::cout << g_impl->ExportDeclLocalNameConst(ctx, decl) << std::endl;

    decl = g_impl->CreateExportDecl1(ctx, const_cast<char *>("CreateExportDecl1"),
                                     const_cast<char *>("ExportLocalName"), exportDef);
    PointerIsNullReturnFalse(decl);

    return true;
}

static bool CreateHandle()
{
    if (!AnnotationTest()) {
        return false;
    }

    if (!ConstTest()) {
        return false;
    }

    if (!EnumTest()) {
        return false;
    }

    if (!InterfaceTest()) {
        return false;
    }

    if (!ClassTest()) {
        return false;
    }

    if (!MethodPropertyTest()) {
        return false;
    }

    if (!TypeTest()) {
        return false;
    }

    if (!LetVarTest()) {
        return false;
    }

    if (!LabelTest()) {
        return false;
    }

    if (!ReadonlyParameterTest()) {
        return false;
    }

    if (!ImportExportTest()) {
        return false;
    }

    return true;
}

static bool DeclarationHandle(es2panda_Context *context)
{
    auto ast = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    ctx = context;
    g_impl->AstNodeIterateConst(ctx, ast, FindLetDef);
    g_impl->AstNodeIterateConst(ctx, ast, FindClassDef);
    g_impl->AstNodeIterateConst(ctx, ast, FindInterfaceDef);
    g_impl->AstNodeIterateConst(ctx, ast, FindImportStat);
    g_impl->AstNodeIterateConst(ctx, ast, FindEnumStat);
    g_impl->AstNodeIterateConst(ctx, ast, FindTypeAliasStat);
    g_impl->AstNodeIterateConst(ctx, ast, FindMainDef);
    g_impl->AstNodeIterateConst(ctx, ast, FindConstDef);
    g_impl->AstNodeIterateConst(ctx, ast, FindLabelDef);
    g_impl->AstNodeIterateConst(ctx, ast, FindExportDef);
    g_impl->AstNodeIterateConst(ctx, ast, FindAnnotationDef);
    g_impl->AstNodeIterateConst(ctx, ast, FindAnnotationUsageDef);
    g_impl->AstNodeIterateConst(ctx, ast, FindReadonlyDef);

    if (!CreateHandle()) {
        return false;
    }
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
    g_impl = GetImpl();

    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = g_impl->CreateConfig(argc - 1, args);
    auto context = g_impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    g_impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    g_impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);
    if (!DeclarationHandle(context)) {
        return TEST_ERROR_CODE;
    }
    g_impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    g_impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    g_impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
    CheckForErrors("ASM", context);
    g_impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    CheckForErrors("BIN", context);
    if (g_impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }
    g_impl->DestroyContext(context);
    g_impl->DestroyConfig(config);
    return 0;
}
// NOLINTEND
