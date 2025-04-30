/* *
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
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 * AstNodeAsTyped
 * AstNodeAsTypedConst
 * AstNodeDumpEtsSrcConst
 * AstNodeIsAsyncConst
 * AstNodeIsFinalConst
 * AstNodeIsProgramConst
 * AstNodeIsReadonlyConst
 * AstNodeIsStatementConst
 * AstNodeIsStaticConst
 * AstNodeIsTypedConst
 * AstNodeIterateConst
 * AstNodeName
 * AstNodeParent
 * AstNodeParentConst
 * AstNodeTypeConst
 * BlockStatementStatements
 * ContextProgram
 * CreateConfig
 * CreateContextFromString
 * CreateLetDecl
 * CreateLetDecl1
 * DeclBindNode
 * DeclIsLetOrConstDeclConst
 * DeclNode
 * DeclNodeConst
 * DeclPossibleTDZConst
 * DestroyConfig
 * ETSUnionTypeIrTypesConst
 * FunctionDeclarationFunction
 * IdentifierName
 * IsBooleanLiteral
 * IsClassDefinition
 * IsETSNullType
 * IsETSTypeReference
 * IsETSUndefinedType
 * IsETSUnionType
 * IsFunctionDeclaration
 * IsMethodDefinition
 * IsNumberLiteral
 * IsTSTypeAliasDeclaration
 * IsVariableDeclaration
 * MethodDefinitionKindConst
 * ProgramAst
 * ProgramDumpConst
 * ProgramDumpSilentConst
 * ProgramIsASTCheckedConst
 * ProgramMarkASTAsChecked
 * ScriptFunctionId
 * TSTypeAliasDeclarationIdConst
 * TSTypeAliasDeclarationTypeAnnotationConst
 * VariableDeclarationDeclaratorsConst
 * VariableDeclarationKindConst
 * VariableDeclaratorInit
 * VariableDeclaratorInitConst
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_numberLetStatement = nullptr;
static es2panda_AstNode *g_boolLetStatement = nullptr;
static es2panda_AstNode *g_tsTypeAliasDeclaration = nullptr;
static es2panda_AstNode *g_plusFunctionDeclaration = nullptr;
static es2panda_AstNode *g_aClassDeclaration = nullptr;
static es2panda_AstNode *g_minusMethodDefinition = nullptr;

static std::string source = R"(
    final class A {
        static minus() {}
        static pi : number = 3.14
    }
    async function plus() : Promise<number>{}
    type combinationType = string | null | undefined
    function add(id: combinationType) {
        console.log(id);
    }

    let b = true;
    let count: number = 10;
    function main()
    {
        const a = 5;
    }
)";

static void FindNumberLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindNumberLet);
        return;
    }
    Es2pandaVariableDeclarationKind kind = g_impl->VariableDeclarationKindConst(g_ctx, ast);
    if (kind != Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindNumberLet);
        return;
    }

    size_t len = 0;
    es2panda_AstNode **declarators = g_impl->VariableDeclarationDeclaratorsConst(g_ctx, ast, &len);
    es2panda_AstNode *declarator = declarators[0];
    es2panda_AstNode *init = g_impl->VariableDeclaratorInit(g_ctx, declarator);
    if (!g_impl->IsNumberLiteral(init)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindNumberLet);
        return;
    }

    g_numberLetStatement = ast;
}

static void FindPlusFunctionDeclaration(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindPlusFunctionDeclaration);
        return;
    }
    es2panda_AstNode *scriptFunc = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    es2panda_AstNode *id = g_impl->ScriptFunctionId(g_ctx, scriptFunc);
    if (strcmp(g_impl->IdentifierName(g_ctx, id), "plus") != 0) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindPlusFunctionDeclaration);
        return;
    }
    g_plusFunctionDeclaration = ast;
}

static void FindMinusMethodDefinition(es2panda_AstNode *ast)
{
    if (!g_impl->IsMethodDefinition(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMinusMethodDefinition);
        return;
    }
    Es2pandaMethodDefinitionKind kind = g_impl->MethodDefinitionKindConst(g_ctx, ast);
    if (kind != Es2pandaMethodDefinitionKind::METHOD_DEFINITION_KIND_METHOD) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMinusMethodDefinition);
        return;
    }

    g_minusMethodDefinition = ast;
}

static void FindAClassDefinition(es2panda_AstNode *ast)
{
    if (!g_impl->IsClassDefinition(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindAClassDefinition);
        return;
    }

    g_aClassDeclaration = ast;
}

static void FindTSTypeAliasDeclaration(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSTypeAliasDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeAliasDeclaration);
        return;
    }
    const es2panda_AstNode *id = g_impl->TSTypeAliasDeclarationIdConst(g_ctx, ast);
    std::string idName(g_impl->IdentifierName(g_ctx, const_cast<es2panda_AstNode *>(id)));
    if (idName != "combinationType") {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeAliasDeclaration);
        return;
    }
    g_tsTypeAliasDeclaration = ast;
}
static void FindBoolLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindBoolLet);
        return;
    }
    Es2pandaVariableDeclarationKind kind = g_impl->VariableDeclarationKindConst(g_ctx, ast);
    if (kind != Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindBoolLet);
        return;
    }
    size_t len = 0;
    es2panda_AstNode **declarators = g_impl->VariableDeclarationDeclaratorsConst(g_ctx, ast, &len);
    es2panda_AstNode *declarator = declarators[0];
    const es2panda_AstNode *init = g_impl->VariableDeclaratorInitConst(g_ctx, declarator);
    if (!g_impl->IsBooleanLiteral(const_cast<es2panda_AstNode *>(init))) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindBoolLet);
        return;
    }
    g_boolLetStatement = ast;
}

std::string ReadFileToString(const std::string &filePath)
{
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Fail to open file: " << filePath << std::endl;
        return "";
    }

    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();
    return content;
}

/*
 * Test DeclBindNode and other CAPIs
 */
static bool TestProgram(es2panda_Context *context)
{
    es2panda_Program *program = g_impl->ContextProgram(context);
    auto programNode = g_impl->ProgramAst(context, program);
    if (!programNode || !g_impl->AstNodeIsProgramConst(context, programNode)) {
        std::cerr << "The programNode is not a program node." << std::endl;
        return false;
    }
    size_t sizeOfStatements = 0;
    auto *statements = g_impl->BlockStatementStatements(context, programNode, &sizeOfStatements);
    if (sizeOfStatements < 1) {
        std::cerr << "The sizeOfStatements is less than 1." << std::endl;
        return false;
    }
    if (!statements[0] || !g_impl->AstNodeIsStatementConst(context, statements[0])) {
        std::cerr << "The statements[0] should be a statement." << std::endl;
        return false;
    }

    std::string curStr(g_impl->ProgramDumpConst(context, program));
    if (curStr.find("compile.ets") == std::string::npos) {
        std::cerr << "TestProgramDumpConst failed" << std::endl;
        return false;
    }

    char buff[FILENAME_MAX];
    getcwd(buff, FILENAME_MAX);
    std::string curPath(buff);
    curPath.append("/plugin_ut_etsbinder_api.out");

    std::string res = ReadFileToString(curPath);
    g_impl->ProgramDumpSilentConst(context, program);
    if (res.find("compile.ets") != std::string::npos) {
        std::cerr << "ProgramDumpSilentConst failed" << std::endl;
        return false;
    }

    g_impl->ProgramMarkASTAsChecked(context, program);
    if (!g_impl->ProgramIsASTCheckedConst(context, program)) {
        std::cerr << "ProgramMarkASTAsChecked failed" << std::endl;
        return false;
    }

    return true;
}

/*
 * Test TSTypeAliasDeclarationTypeAnnotationConst and other CAPIs
 */
static bool Check(es2panda_Context *context)
{
    es2panda_AstNode *typeAnnotation =
        g_impl->TSTypeAliasDeclarationTypeAnnotationConst(context, g_tsTypeAliasDeclaration);
    if (!g_impl->IsETSUnionType(typeAnnotation)) {
        std::cerr << "Fail to perform IsETSUnionType." << std::endl;
        return false;
    }

    size_t expectedNum = 3;
    size_t returnTypeLen = 0;
    es2panda_AstNode **typeNodes = g_impl->ETSUnionTypeIrTypesConst(context, typeAnnotation, &returnTypeLen);
    if (returnTypeLen != expectedNum) {
        std::cerr << "The return type length should be 3." << std::endl;
        return false;
    }
    if (!g_impl->IsETSTypeReference(typeNodes[0])) {
        std::cerr << "Fail to perform IsETSTypeReference." << std::endl;
        return false;
    }
    if (!g_impl->IsETSNullType(typeNodes[1])) {
        std::cerr << "Fail to perform IsETSNullType." << std::endl;
        return false;
    }

    size_t index = 2;
    if (!g_impl->IsETSUndefinedType(typeNodes[index])) {
        std::cerr << "Fail to perform IsETSUndefinedType." << std::endl;
        return false;
    }
    es2panda_AstNode *asNode = g_impl->AstNodeAsTyped(context, typeNodes[1]);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, asNode), "null") != 0) {
        std::cerr << "Fail to perform AstNodeDumpEtsSrcConst." << std::endl;
        return false;
    }
    const es2panda_AstNode *asNodeConst = g_impl->AstNodeAsTypedConst(context, typeNodes[1]);
    if (!asNodeConst) {
        std::cerr << "The asNodeConst is nullptr." << std::endl;
        return false;
    }
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(asNodeConst)), "null") != 0) {
        std::cerr << "The asNodeConst is not null." << std::endl;
        return false;
    }
    if (g_impl->AstNodeIsReadonlyConst(context, const_cast<es2panda_AstNode *>(asNodeConst))) {
        std::cerr << "The asNodeConst is readonly node." << std::endl;
        return false;
    }
    return true;
}

/*
 * Test AstNode part CAPIs
 */
static bool TestAstNodePartCAPIs(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindPlusFunctionDeclaration);
    if (!g_plusFunctionDeclaration) {
        std::cerr << "The g_plusFunctionDeclaration is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *scriptFunc = g_impl->FunctionDeclarationFunction(context, g_plusFunctionDeclaration);
    if (!scriptFunc) {
        std::cerr << "The scriptFunc is nullptr." << std::endl;
        return false;
    }

    if (!g_impl->AstNodeIsAsyncConst(context, scriptFunc)) {
        std::cerr << "The scriptFunc should be async." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindMinusMethodDefinition);
    if (!g_minusMethodDefinition) {
        std::cerr << "Fail to find minus function declaration." << std::endl;
        return false;
    }

    if (!g_impl->AstNodeIsStaticConst(context, g_minusMethodDefinition)) {
        std::cerr << "The minus method in A class should be static." << std::endl;
        return false;
    }

    return true;
}

static bool TestClassdefination(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindAClassDefinition);
    if (!g_aClassDeclaration) {
        std::cerr << "Fail to find A class definition." << std::endl;
        return false;
    }
    if (!g_impl->AstNodeIsFinalConst(context, g_aClassDeclaration)) {
        std::cerr << "The A class should be final." << std::endl;
        return false;
    }

    return true;
}

static bool TestDeclBindNodeEx(es2panda_Context *context)
{
    es2panda_Declaration *declaration = g_impl->CreateLetDecl(context, const_cast<char *>("CreateLetDecl"));
    g_impl->DeclBindNode(context, declaration, g_numberLetStatement);
    if (!g_impl->DeclNode(context, declaration)) {
        std::cerr << "DeclNode execution failed" << std::endl;
        return false;
    }

    if (!g_impl->DeclNodeConst(context, declaration)) {
        std::cerr << "DeclNodeConst execution failed" << std::endl;
        return false;
    }

    return true;
}

/*
 * Test DeclPossibleTDZConst and other CAPIs
 */
static bool TestDeclBindNode(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindNumberLet);
    if (!g_numberLetStatement) {
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindBoolLet);
    if (!g_boolLetStatement) {
        return false;
    }

    es2panda_AstNode *parentNode = g_impl->AstNodeParent(context, g_numberLetStatement);
    std::string nodeName(g_impl->AstNodeName(parentNode));
    if (nodeName != "ETSModule") {
        std::cerr << "AstNodeParent failed" << std::endl;
        return false;
    }

    const es2panda_AstNode *parentNode2 = g_impl->AstNodeParentConst(context, g_numberLetStatement);
    std::string nodeName2(g_impl->AstNodeName(const_cast<es2panda_AstNode *>(parentNode2)));
    if (nodeName2 != "ETSModule") {
        std::cerr << "the parentNode2 should has program node." << std::endl;
        return false;
    }

    size_t len = 0;
    es2panda_AstNode **declarators = g_impl->VariableDeclarationDeclaratorsConst(g_ctx, g_boolLetStatement, &len);
    es2panda_AstNode *boolInit = g_impl->VariableDeclaratorInit(g_ctx, declarators[0]);
    Es2pandaAstNodeType nodeType = g_impl->AstNodeTypeConst(context, boolInit);
    if (nodeType != Es2pandaAstNodeType::AST_NODE_TYPE_BOOLEAN_LITERAL) {
        std::cerr << "booleannode type should be boolean literal." << std::endl;
        return false;
    }

    es2panda_Declaration *numberDecl =
        g_impl->CreateLetDecl1(context, const_cast<char *>("CreateLetDecl1"), g_numberLetStatement);
    if (!g_impl->DeclIsLetOrConstDeclConst(context, numberDecl)) {
        std::cerr << "The decl should be a let declaration." << std::endl;
        return false;
    }
    if (!g_impl->DeclPossibleTDZConst(context, numberDecl)) {
        std::cerr << "The decl PossibleTDZ should be true." << std::endl;
        return false;
    }

    if (!g_impl->AstNodeIsTypedConst(context, boolInit)) {
        std::cerr << "The boolInit should be  boolean type." << std::endl;
        return false;
    }

    if (!TestDeclBindNodeEx(context)) {
        return false;
    }

    return true;
}

/*
 * Various testing entrances
 */
static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindNumberLet);
    g_impl->AstNodeIterateConst(context, ast, FindTSTypeAliasDeclaration);
    if (!g_numberLetStatement || !g_tsTypeAliasDeclaration) {
        std::cerr << "Fail to perform FindNumberLet or FindTSTypeAliasDeclaration." << std::endl;
        return false;
    }
    if (!TestProgram(context)) {
        return false;
    }

    if (!Check(context)) {
        return false;
    }

    if (!TestAstNodePartCAPIs(context, ast)) {
        return false;
    }

    if (!TestClassdefination(context, ast)) {
        return false;
    }

    if (!TestDeclBindNode(context, ast)) {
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
    g_ctx = g_impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }
    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, Handle);
    if (retCode != 0) {
        std::cerr << "Fail to execute on AfterParse phase" << std::endl;
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
