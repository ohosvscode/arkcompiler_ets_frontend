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
 *   AstNodeDumpJSONConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeRebind
 *   AstNodeRecheck
 *   AstNodeSetParent
 *   BlockStatementSetStatements
 *   ContextProgram
 *   ContextState
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   CreateUnaryExpression
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   DestroyContext
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsFunctionDeclaration
 *   IsUnaryExpression
 *   ProceedToState
 *   ProgramAst
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   UnaryExpressionArgument
 *   UnaryExpressionArgumentConst
 *   UnaryExpressionOperatorTypeConst
 *   UpdateUnaryExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *unaryExpression = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
    let a = 5;
    let b = -a;
})");

static void FindUnaryExpressionLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsUnaryExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindUnaryExpressionLet);
        return;
    }
    unaryExpression = ast;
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
 *  Test the CreateUnaryExpression scene contents
 */
static bool CreateUnaryExpressionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindUnaryExpressionLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || unaryExpression == nullptr) {
        return false;
    }

    es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(context, 42);
    es2panda_AstNode *unaryExpr =
        g_impl->CreateUnaryExpression(context, numberLiteral, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS);

    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("Var"));
    auto declarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, unaryExpr);

    es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &declarator, 1);

    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    es2panda_AstNode *statement[1] = {variableDecl};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, statement, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindUnaryExpressionLet);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("var Var = -(42);") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the UpdateUnaryExpression scene contents
 */
static bool UpdateUnaryExpressionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindUnaryExpressionLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || unaryExpression == nullptr) {
        return false;
    }

    es2panda_AstNode *newNumberLiteral = g_impl->CreateNumberLiteral(context, 45);
    es2panda_AstNode *newUnaryExpr = g_impl->UpdateUnaryExpression(context, unaryExpression, newNumberLiteral,
                                                                   Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS);

    es2panda_AstNode *newVarIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("newVar"));
    auto newDeclarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, newVarIdent, newUnaryExpr);

    es2panda_AstNode *newVariableDecl = g_impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &newDeclarator, 1);

    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    es2panda_AstNode *newStatement[1] = {newVariableDecl};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, newStatement, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindUnaryExpressionLet);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("var newVar = -(45);") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the content of the StatsUnaryExpression scene property
 */
static bool StatsUnaryExpression(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    int type = 10;
    Es2pandaTokenType tokenType = g_impl->UnaryExpressionOperatorTypeConst(context, unaryExpression);
    if (tokenType != type) {
        return false;
    }
    es2panda_AstNode *argument = g_impl->UnaryExpressionArgument(context, unaryExpression);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, argument), "45") == 0)) {
        return false;
    }
    const es2panda_AstNode *argumentConst = g_impl->UnaryExpressionArgumentConst(context, unaryExpression);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(argumentConst)), "45") == 0)) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (!CreateUnaryExpressionHandle(context, ast)) {
        return false;
    }
    if (!UpdateUnaryExpressionHandle(context, ast)) {
        return false;
    }
    if (!StatsUnaryExpression(context, ast)) {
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