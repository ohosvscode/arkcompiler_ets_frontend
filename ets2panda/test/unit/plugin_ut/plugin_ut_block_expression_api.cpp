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
/**
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeScopeConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   BlockStatementAddTrailingBlock
 *   BlockStatementSetScope
 *   BlockStatementSetStatements
 *   BlockStatementStatements
 *   CreateBlockStatement
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsBlockStatement
 *   IsFunctionDeclaration
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   UpdateBlockStatement
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *blockStatement = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string("function main() { \nlet a = 5;\n }");

static void FindBlockStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsBlockStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindBlockStatementLet);
        return;
    }
    blockStatement = ast;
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
        return;
    }
    mainScriptFunc = scriptFunc;
}

static void changeParent(es2panda_AstNode *child)
{
    g_impl->AstNodeSetParent(newCtx, child, parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    newCtx = context;
    parNode = node;
    g_impl->AstNodeIterateConst(context, node, changeParent);
}

/*
 *  Test the CreateBlockStatement scene contents
 */
static bool CreateBlockStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindBlockStatementLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || blockStatement == nullptr) {
        return false;
    }

    es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(context, 20);
    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("var"));
    auto declarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);

    es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

    es2panda_AstNode *createBlock = g_impl->CreateBlockStatement(g_ctx, &variableDecl, 1);
    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    es2panda_AstNode *statement[1] = {createBlock};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, statement, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindBlockStatementLet);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("let var = 20;") == std::string::npos) {
        std::cout << "Fail to find create statement value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the UpdateBlockStatement scene contents
 */
es2panda_AstNode *UpdateBlockStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsBlockStatement(ast)) {
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(g_ctx, 22);
        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newVar"));
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);
        auto createDeclaration = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
        es2panda_AstNode *updateBlock = g_impl->UpdateBlockStatement(g_ctx, ast, &createDeclaration, 1);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, declarator);
        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, createDeclaration);
        g_impl->AstNodeSetParent(g_ctx, createDeclaration, updateBlock);
        return updateBlock;
    }
    return ast;
}

/*
 *  Test the content of the StatsBlockStatement scene property
 */
static bool StatsBlockStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_Scope *scope = g_impl->AstNodeScopeConst(context, blockStatement);
    g_impl->BlockStatementSetScope(context, blockStatement, scope);
    g_impl->BlockStatementAddTrailingBlock(context, blockStatement, nullptr, nullptr);
    size_t len = 0;
    auto statements = g_impl->BlockStatementStatements(context, blockStatement, &len);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *statements), "let newVar = 22;") != 0) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (!CreateBlockStatementHandle(context, ast)) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateBlockStatementHandle,
                                                const_cast<char *>("UpdateBlockStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindBlockStatementLet);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("let newVar = 22;") == std::string::npos) {
        std::cout << "Fail to find update statement value." << std::endl;
        return false;
    }

    if (!StatsBlockStatementHandle(context, ast)) {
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
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND