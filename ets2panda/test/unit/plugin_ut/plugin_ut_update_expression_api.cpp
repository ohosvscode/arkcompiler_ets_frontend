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
 *   AstNodeDumpJSONConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeRebind
 *   AstNodeRecheck
 *   AstNodeSetParent
 *   BlockStatementSetStatements
 *   BlockStatementStatements
 *   ContextProgram
 *   ContextState
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateUpdateExpression
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   DestroyContext
 *   ExpressionStatementSetExpression
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsFunctionDeclaration
 *   IsUpdateExpression
 *   IsVariableDeclaration
 *   ProceedToState
 *   ProgramAst
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   UpdateExpressionArgument
 *   UpdateExpressionArgumentConst
 *   UpdateExpressionIsPrefixConst
 *   UpdateExpressionOperatorTypeConst
 *   UpdateUpdateExpression
 *   UpdateVariableDeclaration
 *   VariableDeclarationDeclaratorsConst
 *   VariableDeclaratorInit
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *updateExpression = nullptr;
static es2panda_AstNode *variableDeclaration = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
    let a = 5;
    a++;
})");

static void FindUpdateExpressionLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsUpdateExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindUpdateExpressionLet);
        return;
    }
    updateExpression = ast;
}

static void FindVariableDeclarationLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindVariableDeclarationLet);
        return;
    }
    variableDeclaration = ast;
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
 *  Test the CreateUpdateExpression scene contents
 */
static bool CreateUpdateExpressionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindUpdateExpressionLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    g_impl->AstNodeIterateConst(context, ast, FindVariableDeclarationLet);
    if (mainScriptFunc == nullptr || updateExpression == nullptr || variableDeclaration == nullptr) {
        return false;
    }

    size_t n = 0;
    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    auto mainStatements = g_impl->BlockStatementStatements(context, mainFuncBody, &n);
    auto assertStatementTest = g_impl->UpdateExpressionArgument(context, mainStatements[1]);

    es2panda_AstNode *paramType = g_impl->CreateIdentifier1(context, const_cast<char *>("b"));
    es2panda_AstNode *createUpdate =
        g_impl->CreateUpdateExpression(context, paramType, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS_MINUS, false);

    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("b"));
    auto declarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent,
        g_impl->VariableDeclaratorInit(
            context, g_impl->VariableDeclarationDeclaratorsConst(context, variableDeclaration, &n)[0]));

    auto updateDeclaration = g_impl->UpdateVariableDeclaration(
        context, variableDeclaration, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

    g_impl->ExpressionStatementSetExpression(context, assertStatementTest, createUpdate);

    es2panda_AstNode *Statement[2] = {updateDeclaration, assertStatementTest};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, Statement, 2U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindUpdateExpressionLet);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("(b--);") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the UpdateUpdateExpression scene contents
 */
static bool UpdateUpdateExpressionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindUpdateExpressionLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    g_impl->AstNodeIterateConst(context, ast, FindVariableDeclarationLet);
    if (mainScriptFunc == nullptr || updateExpression == nullptr) {
        return false;
    }

    size_t n = 0;
    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    auto mainStatements = g_impl->BlockStatementStatements(context, mainFuncBody, &n);
    auto assertStatementTest = g_impl->UpdateExpressionArgument(context, mainStatements[1]);

    es2panda_AstNode *paramType = g_impl->CreateIdentifier1(context, const_cast<char *>("c"));
    es2panda_AstNode *createUpdate = g_impl->UpdateUpdateExpression(
        context, updateExpression, paramType, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS_MINUS, false);

    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("c"));
    auto declarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent,
        g_impl->VariableDeclaratorInit(
            context, g_impl->VariableDeclarationDeclaratorsConst(context, variableDeclaration, &n)[0]));

    auto updateDeclaration = g_impl->UpdateVariableDeclaration(
        context, variableDeclaration, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

    g_impl->ExpressionStatementSetExpression(context, assertStatementTest, createUpdate);

    es2panda_AstNode *Statement[2] = {updateDeclaration, assertStatementTest};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, Statement, 2U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindUpdateExpressionLet);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("(c--);") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the content of the UpdateUpdateExpression scene property
 */
static bool StatsUpdateExpressionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    int tokenType = 13;
    if (!(g_impl->UpdateExpressionOperatorTypeConst(context, updateExpression) == tokenType)) {
        return false;
    }

    es2panda_AstNode *argument = g_impl->UpdateExpressionArgument(context, updateExpression);
    if (strcmp(g_impl->IdentifierName(context, argument), const_cast<char *>("c")) != 0) {
        return false;
    }
    const es2panda_AstNode *argumentConst = g_impl->UpdateExpressionArgumentConst(context, updateExpression);
    if (strcmp(g_impl->IdentifierName(context, const_cast<es2panda_AstNode *>(argumentConst)),
               const_cast<char *>("c")) != 0) {
        return false;
    }

    if (g_impl->UpdateExpressionIsPrefixConst(context, updateExpression)) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (!CreateUpdateExpressionHandle(context, ast)) {
        return false;
    }
    if (!UpdateUpdateExpressionHandle(context, ast)) {
        return false;
    }
    if (!StatsUpdateExpressionHandle(context, ast)) {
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