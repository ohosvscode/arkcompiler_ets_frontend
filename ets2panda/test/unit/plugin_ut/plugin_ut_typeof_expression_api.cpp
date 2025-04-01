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
 *   AstNodeSetParent
 *   BlockStatementSetStatements
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   CreateTypeofExpression
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsFunctionDeclaration
 *   IsTypeofExpression
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   TypeofExpressionArgumentConst
 *   UpdateTypeofExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *typeofExpression = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
  let type = typeof 5;
})");

static void FindObjectExpressionLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsTypeofExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindObjectExpressionLet);
        return;
    }
    typeofExpression = ast;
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
 *  Test the CreateTypeofExpressionHandle scene contents
 */
static bool CreateTypeofExpressionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindObjectExpressionLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (typeofExpression == nullptr || mainScriptFunc == nullptr) {
        return false;
    }

    es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(context, 42);
    es2panda_AstNode *typeofExpr = g_impl->CreateTypeofExpression(context, numberLiteral);
    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("type"));
    auto declarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, typeofExpr);

    es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &declarator, 1);

    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    es2panda_AstNode *Statement[1] = {variableDecl};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, Statement, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindObjectExpressionLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("typeof 42") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }

    const es2panda_AstNode *typeofArgumentConst = g_impl->TypeofExpressionArgumentConst(context, typeofExpression);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(typeofArgumentConst)), "42") !=
        0) {
        return false;
    }
    return true;
}

/*
 *  Test the CreateTypeofExpressionHandle scene contents
 */
static bool UpdateTypeofExpressionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindObjectExpressionLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || typeofExpression == nullptr) {
        return false;
    }

    es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(context, 50);
    es2panda_AstNode *typeofExpr = g_impl->UpdateTypeofExpression(context, typeofExpression, numberLiteral);
    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("type"));
    auto declarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, typeofExpr);
    es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &declarator, 1);

    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    es2panda_AstNode *Statement[1] = {variableDecl};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, Statement, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindObjectExpressionLet);

    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("typeof 50") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (!CreateTypeofExpressionHandle(context, ast)) {
        return false;
    }
    if (!UpdateTypeofExpressionHandle(context, ast)) {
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