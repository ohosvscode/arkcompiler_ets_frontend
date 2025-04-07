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
#include <cstring>
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 *   AllocMemory
 *   AstNodeDumpEtsSrcConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   BlockStatementSetStatements
 *   BlockStatementStatements
 *   ContextProgram
 *   CreateConfig
 *   CreateContextFromFile
 *   CreateETSNewClassInstanceExpression
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart
 *   CreateIdentifier1
 *   CreateTSQualifiedName
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IdentifierNameConst
 *   IsFunctionDeclaration
 *   IsTSQualifiedName
 *   IsVariableDeclarator
 *   ProgramAst
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   TSQualifiedNameLeft
 *   TSQualifiedNameLeftConst
 *   TSQualifiedNameNameConst
 *   TSQualifiedNameResolveLeftMostQualifiedName
 *   TSQualifiedNameResolveLeftMostQualifiedNameConst
 *   TSQualifiedNameRight
 *   TSQualifiedNameRightConst
 *   UpdateIdentifier1
 *   UpdateTSQualifiedName
 *   VariableDeclaratorId
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *g_findStatement = nullptr;
static es2panda_AstNode *g_letStatement = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_mainScriptFunc = nullptr;
es2panda_AstNode *g_parNode = nullptr;
es2panda_Context *g_newCtx = nullptr;

static void FindTSQualifiedName(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSQualifiedName(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSQualifiedName);
        return;
    }

    g_findStatement = ast;
}

static void FindLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclarator(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLet);
        return;
    }

    if (ast == nullptr || std::string("b") != g_impl->IdentifierName(g_ctx, g_impl->VariableDeclaratorId(g_ctx, ast))) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLet);
        return;
    }

    g_letStatement = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMainDef);
        return;
    }

    auto scriptFunc = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    if (scriptFunc == nullptr ||
        std::string("main") != g_impl->IdentifierName(g_ctx, g_impl->ScriptFunctionId(g_ctx, scriptFunc))) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMainDef);
        return;
    }

    g_mainScriptFunc = scriptFunc;
}

static void changeParent(es2panda_AstNode *child)
{
    g_impl->AstNodeSetParent(g_newCtx, child, g_parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    g_newCtx = context;
    g_parNode = node;
    g_impl->AstNodeIterateConst(context, node, changeParent);
}

static bool VerifyLet(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindLet);
    if (!g_letStatement) {
        std::cout << "Fail to find given declaratior." << std::endl;
        return false;
    }

    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, g_letStatement), "b = new all.bar1()") != 0) {
        std::cout << "Fail to mount new created node to ast." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test creating a TSQualifiedName node and mounting to ast
 *  Add new let statement such as "let b = new bar2();"
 */
static bool TestTSQualifiedNameCreate(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *nodeName = g_impl->CreateIdentifier1(context, const_cast<char *>("all"));
    es2panda_AstNode *newLeft = nodeName;
    es2panda_AstNode *newRight = g_impl->CreateIdentifier1(context, const_cast<char *>("bar1"));
    es2panda_AstNode *newQualifiedName = g_impl->CreateTSQualifiedName(context, newLeft, newRight);
    if (!newQualifiedName) {
        std::cout << "The newQualifiedName is nullptr." << std::endl;
        return false;
    }

    g_impl->AstNodeSetParent(context, newLeft, newQualifiedName);
    g_impl->AstNodeSetParent(context, newRight, newQualifiedName);
    es2panda_AstNode *refPartNode = g_impl->CreateETSTypeReferencePart(context, newQualifiedName, nullptr, nullptr);
    g_impl->AstNodeSetParent(context, newQualifiedName, refPartNode);
    es2panda_AstNode *typeRefNode = g_impl->CreateETSTypeReference(context, refPartNode);
    g_impl->AstNodeSetParent(context, refPartNode, typeRefNode);

    es2panda_AstNode *newExpr = g_impl->CreateETSNewClassInstanceExpression(context, typeRefNode, nullptr, 0);
    if (!newExpr) {
        std::cout << "The newExpr is nullptr." << std::endl;
        return false;
    }

    g_impl->AstNodeSetParent(context, typeRefNode, newExpr);
    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("b"));
    auto declarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, newExpr);
    g_impl->AstNodeSetParent(context, varIdent, declarator);
    g_impl->AstNodeSetParent(context, newExpr, declarator);

    auto declaration = g_impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
    g_impl->AstNodeSetParent(context, declarator, declaration);

    auto mainFuncBody = g_impl->ScriptFunctionBody(context, g_mainScriptFunc);
    size_t sizeOfStatements = 0;
    auto *statements = g_impl->BlockStatementStatements(context, mainFuncBody, &sizeOfStatements);
    es2panda_AstNode **newStatements = static_cast<es2panda_AstNode **>(
        g_impl->AllocMemory(context, sizeOfStatements + 1, sizeof(es2panda_AstNode *)));
    for (size_t i = 0; i < sizeOfStatements; i++) {
        newStatements[i] = statements[i];
    }

    newStatements[sizeOfStatements] = declaration;
    g_impl->BlockStatementSetStatements(context, mainFuncBody, newStatements, sizeOfStatements + 1);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    if (!VerifyLet(context, ast)) {
        std::cout << "Fail to verify mounting." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *Traverse(es2panda_AstNode *ast)
{
    if (g_impl->IsTSQualifiedName(ast)) {
        es2panda_AstNode *nameLeft = g_impl->TSQualifiedNameLeft(g_ctx, ast);
        es2panda_AstNode *nameRight = g_impl->TSQualifiedNameRight(g_ctx, ast);
        if (strcmp(g_impl->IdentifierName(g_ctx, nameRight), "bar2") == 0) {
            return ast;
        }

        es2panda_AstNode *newrightId = g_impl->UpdateIdentifier1(g_ctx, nameRight, const_cast<char *>("bar2"));
        if (newrightId) {
            es2panda_AstNode *nameUpdate = g_impl->UpdateTSQualifiedName(g_ctx, g_findStatement, nameLeft, newrightId);
            if (nameUpdate) {
                return nameUpdate;
            }
        }
    }

    return ast;
}

/*
 *  Test updating tsqualified name node
 *  "let b = new bar1();" is updated to "let b = new bar2();"
 */
static bool TestTSQualifiedNameUpdate(es2panda_AstNode *ast)
{
    std::string expectedStr("let b = new all.bar2();");
    auto program = g_impl->ContextProgram(g_ctx);
    auto root = g_impl->ProgramAst(g_ctx, program);

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, root, Traverse, const_cast<char *>("Traverse"));
    std::string letStatement(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (letStatement.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to update tsqualifiedname right node." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test TSQualifiedName class CAPIs other than create and update ones
 */
static bool TestTSQualifiedNameCAPIsEx(es2panda_Context *context, char *qualifiedNameStr)
{
    char *nameString = g_impl->TSQualifiedNameNameConst(context, g_findStatement);
    if (!nameString) {
        std::cout << "The nameString is nullptr." << std::endl;
        return false;
    }

    if (strcmp(nameString, "all.bar2") != 0) {
        std::cout << "The nameString is not an expected value." << std::endl;
        return false;
    }

    es2panda_AstNode *nameResolve = g_impl->TSQualifiedNameResolveLeftMostQualifiedName(context, g_findStatement);
    if (!nameResolve) {
        std::cout << "The nameResolve is nullptr." << std::endl;
        return false;
    }

    if (strcmp(qualifiedNameStr, g_impl->AstNodeDumpEtsSrcConst(context, nameResolve)) != 0) {
        std::cout << "The nameResolve is not an expected node." << std::endl;
        return false;
    }

    const es2panda_AstNode *nameResolveConst =
        g_impl->TSQualifiedNameResolveLeftMostQualifiedNameConst(context, g_findStatement);
    if (!nameResolveConst) {
        std::cout << "The nameResolveConst is nullptr." << std::endl;
        return false;
    }

    if (strcmp(qualifiedNameStr,
               g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(nameResolveConst))) != 0) {
        std::cout << "The nameResolveConst is not an expected node." << std::endl;
        return false;
    }

    es2panda_AstNode *newNameResolve = g_impl->TSQualifiedNameResolveLeftMostQualifiedName(context, g_findStatement);
    if (!newNameResolve) {
        std::cout << "The newNameResolve is nullptr." << std::endl;
        return false;
    }

    if (strcmp(qualifiedNameStr, g_impl->AstNodeDumpEtsSrcConst(context, newNameResolve)) != 0) {
        std::cout << "The newNameResolve is not an expected node." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test TSQualifiedName class CAPIs other than create and update ones
 */
static bool TestTSQualifiedNameCAPIs(es2panda_Context *context)
{
    char *qualifiedNameStr = g_impl->AstNodeDumpEtsSrcConst(context, g_findStatement);
    const es2panda_AstNode *nameLeftConst = g_impl->TSQualifiedNameLeftConst(context, g_findStatement);
    if (!nameLeftConst) {
        std::cout << "The nameLeftConst is nullptr." << std::endl;
        return false;
    }

    if (strcmp(g_impl->IdentifierName(context, const_cast<es2panda_AstNode *>(nameLeftConst)), "all") != 0) {
        std::cout << "The nameLeftConst is not all." << std::endl;
        return false;
    }

    es2panda_AstNode *nameLeft = g_impl->TSQualifiedNameLeft(context, g_findStatement);
    if (!nameLeft) {
        std::cout << "The nameLeft is nullptr." << std::endl;
        return false;
    }

    if (strcmp(g_impl->IdentifierName(context, nameLeft), "all") != 0) {
        std::cout << "The nameLeft is not all." << std::endl;
        return false;
    }

    const es2panda_AstNode *nameRightConst = g_impl->TSQualifiedNameRightConst(context, g_findStatement);
    if (!nameRightConst) {
        std::cout << "The nameRightConst is nullptr." << std::endl;
        return false;
    }

    if (strcmp(g_impl->IdentifierName(context, const_cast<es2panda_AstNode *>(nameRightConst)), "bar2") != 0) {
        std::cout << "The nameRightConst is not bar2." << std::endl;
        return false;
    }

    es2panda_AstNode *nameRight = g_impl->TSQualifiedNameRight(context, g_findStatement);
    if (!nameRight) {
        std::cout << "The nameRight is nullptr." << std::endl;
        return false;
    }

    if (strcmp(g_impl->IdentifierName(context, nameRight), "bar2") != 0) {
        std::cout << "The nameRight name is not bar2." << std::endl;
        return false;
    }

    if (strcmp(g_impl->IdentifierNameConst(context, nameRight), "bar2") != 0) {
        std::cout << "The nameRight const name is not bar2." << std::endl;
        return false;
    }

    if (!TestTSQualifiedNameCAPIsEx(context, qualifiedNameStr)) {
        return false;
    }

    return true;
}

/*
 *  Testing qualifiedname capis
 */
static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSQualifiedName);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (!g_findStatement || !g_mainScriptFunc) {
        std::cout << "The g_findStatement or g_mainScriptFunc is nullprt." << std::endl;
        return false;
    }

    if (!g_findStatement) {
        std::cout << "The g_findStatement is nullptr." << std::endl;
        return false;
    }

    if (!TestTSQualifiedNameCAPIs(context)) {
        return false;
    }

    if (!TestTSQualifiedNameCreate(context, ast)) {
        return false;
    }

    if (!TestTSQualifiedNameUpdate(ast)) {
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
    g_ctx = g_impl->CreateContextFromFile(config, argv[argc - 1]);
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
