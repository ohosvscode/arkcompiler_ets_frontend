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
 *   es2panda_Declaration *(*CreateReadonlyDecl1)(es2panda_Context *context, char *name, es2panda_AstNode *declNode);
 *   es2panda_Declaration *(*CreateParameterDecl)(es2panda_Context *context, char *name);
 *   es2panda_Declaration *(*CreateImportDecl)(es2panda_Context *context, char *importName, char *localName);
 *   es2panda_Declaration *(*CreateExportDecl)(es2panda_Context *context, char *exportName, char *localName);
 *   es2panda_Declaration *(*CreateExportDecl1)(es2panda_Context *context, char *exportName, char *localName, es2panda_AstNode *node);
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
import {AA, foo} from "./export.sts"

// Annotation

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


std::string       letName;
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


#define CREATETEST(func, funName)\
    decl = g_impl->func(ctx, GetMemName(funName));\
    PrintNameType(decl);

#define CREATENODETEST(func, funName, AstNode)\
    if (AstNode)\
    {\
        decl = g_impl->func(ctx, GetMemName(funName), AstNode);\
        PrintNameType(decl);\
    }

static void printAstNode(es2panda_AstNode * ast)
{
    std::cout << g_impl->AstNodeDumpJSONConst(ctx, ast) << std::endl << std::endl;
}

static void PrintNameType(es2panda_Declaration* decl)
{
    std::cout << "decl name: " << g_impl->DeclNameConst(ctx, decl) << std::endl;
    std::cout << "decl type: " << g_impl->DeclTypeConst(ctx, decl) << std::endl;
    std::cout << std::endl;
}

static char* GetMemName(const char * nameConst)
{
    std::string name = std::string(nameConst);
    auto *memForName = static_cast<char *>(g_impl->AllocMemory(ctx, name.size() + 1, 1));
    std::copy_n(name.c_str(), name.size() + 1, memForName);
    return memForName;
}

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
    if (!g_impl->IsClassDefinition(ast) || std::string("A") != g_impl->IdentifierName(ctx, g_impl->ClassDefinitionIdent(ctx, ast))) {
        g_impl->AstNodeIterateConst(ctx, ast, FindClassDef);
        return;
    }
    classDef = ast;
    // printAstNode(classDef);
}

static void FindInterfaceDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSInterfaceDeclaration(ast) || std::string("IPerson") != g_impl->IdentifierName(ctx, g_impl->TSInterfaceDeclarationId(ctx, ast))) {
        g_impl->AstNodeIterateConst(ctx, ast, FindInterfaceDef);
        return;
    }
    interfaceDef = ast;
}

static void FindImportStat(es2panda_AstNode *ast)
{
    //
    if (!g_impl->IsImportDeclaration(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindImportStat);
        return;
    }
    importStat = ast;
    printAstNode(importStat);
}

static void FindEnumStat(es2panda_AstNode *ast)
{
    //
    if (!g_impl->IsTSEnumDeclaration(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindEnumStat);
        return;
    }
    enumDef = ast;
    // printAstNode(enumDef);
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
            g_impl->AstNodeIterateConst(ctx, ast, FindMainDef);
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
    // printAstNode(exportDef);
}

static void FindAnnotationDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsAnnotationDeclaration(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindAnnotationDef);
        return;
    }
    annotationDef = ast;
    std::cout << "FindAnnotationDef" << std::endl;
    printAstNode(annotationDef);
}

static void FindAnnotationUsageDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsAnnotationUsage(ast)) {
        g_impl->AstNodeIterateConst(ctx, ast, FindAnnotationUsageDef);
        return;
    }
    annotationUsageDef = ast;
    std::cout << "FindAnnotationUsageDef" << std::endl;
    printAstNode(annotationUsageDef);
}

static void CreateHandle()
{
    es2panda_Declaration *decl = nullptr;

    CREATETEST(CreateAnnotationDecl, "CreateAnnotationDecl");
    if (g_impl->DeclNode(ctx, decl)) {
        std::cout << "DeclNode was successfully executed" << std::endl;
    } else {
        std::cout << "DeclNode execution failed" << std::endl;
    }

    if (g_impl->DeclNodeConst(ctx, decl)) {
        std::cout << "DeclNodeConst was successfully executed" << std::endl;
    } else {
        std::cout << "DeclNodeConst execution failed" << std::endl;
    }

    CREATETEST(CreateAnnotationUsageVarbinder, "CreateAnnotationUsageVarbinder");


    CREATETEST(CreateConstDecl, "CreateConstDecl");
    CREATENODETEST(CreateConstDecl1, "CreateConstDecl1", constStat);
    std::cout << "Decl is Const: " << g_impl->DeclIsLetOrConstDeclConst(ctx, decl) << std::endl;

    CREATETEST(CreateEnumDecl, "CreateEnumDecl");

    CREATETEST(CreateInterfaceDecl, "CreateInterfaceDecl");
    CREATENODETEST(CreateInterfaceDecl1, "CreateInterfaceDecl1", interfaceDef);


    CREATETEST(CreateClassDecl, "CreateClassDecl");
    CREATENODETEST(CreateClassDecl1, "CreateClassDecl1", classDef);

    CREATENODETEST(CreateFunctionDecl, "CreateFunctionDecl", mainFuncDef);

    CREATETEST(CreateTypeParameterDecl, "CreateTypeParameterDecl");

    CREATETEST(CreatePropertyDecl, "CreatePropertyDecl");

    CREATETEST(CreateMethodDecl, "CreateMethodDecl");

    CREATETEST(CreateTypeAliasDecl, "CreateTypeAliasDecl");
    CREATENODETEST(CreateTypeAliasDecl1, "CreateTypeAliasDecl1", typeAliasDef);

    CREATETEST(CreateNameSpaceDecl, "CreateNameSpaceDecl");

    CREATETEST(CreateVarDecl, "CreateVarDecl");

    CREATETEST(CreateLetDecl, "CreateLetDecl");
    g_impl->DeclBindNode(ctx, decl, letStatement);
    CREATENODETEST(CreateLetDecl1, "CreateLetDecl1", letStatement);
    std::cout << "Decl is Let: " << g_impl->DeclIsLetOrConstDeclConst(ctx, decl) << std::endl;

    CREATETEST(CreateLabelDecl, "CreateLabelDecl");
    CREATENODETEST(CreateLabelDecl1, "CreateLabelDecl1", labelStat);


    CREATETEST(CreateReadonlyDecl, "CreateReadonlyDecl");

    CREATETEST(CreateParameterDecl, "CreateParameterDecl");

    decl = g_impl->CreateImportDecl(ctx, GetMemName("CreateImportDecl"), GetMemName("ImportLocalName"));
    PrintNameType(decl);
    std::cout << g_impl->ImportDeclImportNameConst(ctx, decl) << std::endl;
    std::cout << g_impl->ImportDeclLocalNameConst(ctx, decl) << std::endl;

    decl = g_impl->CreateExportDecl(ctx,  GetMemName("CreateExportDecl"), GetMemName("ExportLocalName"));
    std::cout << g_impl->ExportDeclExportNameConst(ctx, decl) << std::endl;
    std::cout << g_impl->ExportDeclLocalNameConst(ctx, decl) << std::endl;
    PrintNameType(decl);

    decl = g_impl->CreateExportDecl1(ctx,  GetMemName("CreateExportDecl1"), GetMemName("ExportLocalName"), exportDef);
    std::cout << g_impl->ExportDeclExportNameConst(ctx, decl) << std::endl;
    std::cout << g_impl->ExportDeclLocalNameConst(ctx, decl) << std::endl;
    PrintNameType(decl);


    decl = g_impl->CreateEnumLiteralDecl(ctx, GetMemName("CreateEnumLiteralDecl"), true);
    std::cout << g_impl->EnumLiteralDeclIsConstConst(ctx, decl) << std::endl;
    PrintNameType(decl);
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

    CreateHandle();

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
    std::cout << "LOAD SUCCESS" << std::endl;
    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = g_impl->CreateConfig(argc - 1, args);
    auto context = g_impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    g_impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);
    if (!DeclarationHandle(context)) {
        std::cerr << "FAILED TO execute on AfterPrase phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    g_impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);
    if (!DeclarationHandle(context)) {
        std::cerr << "FAILED TO execute on AfterBind phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    g_impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);
    if (!DeclarationHandle(context)) {
        std::cerr << "FAILED TO execute on AfterCheck phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    g_impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);
    if (!DeclarationHandle(context)) {
        std::cerr << "FAILED TO execute on AfterLowering phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    std::cout << "Start ES2PANDA_STATE_ASM_GENERATED " << std::endl;
    g_impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
    CheckForErrors("ASM", context);

    std::cout << "Start ES2PANDA_STATE_BIN_GENERATED " << std::endl;
    g_impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    CheckForErrors("BIN", context);
    if (g_impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }

    std::cout << "Start DestroyContext " << std::endl;
    g_impl->DestroyContext(context);
    std::cout << "Start DestroyConfig " << std::endl;
    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
