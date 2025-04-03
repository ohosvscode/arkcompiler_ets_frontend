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
 *   AssertStatementSecondConst
 *   AssertStatementTest
 *   AssertStatementTestConst
 *   AstNodeDumpEtsSrcConst
 *   AstNodeDumpJSONConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeRebind
 *   AstNodeRecheck
 *   AstNodeSetParent
 *   BinaryExpressionSetLeft
 *   BlockStatementSetStatements
 *   BlockStatementStatements
 *   ContextProgram
 *   ContextState
 *   CreateAssertStatement
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateStringLiteral1
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   DestroyContext
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsAssertStatement
 *   IsFunctionDeclaration
 *   IsVariableDeclaration
 *   ProceedToState
 *   ProgramAst
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   UpdateAssertStatement
 *   VariableDeclarationDeclaratorsConst
 *   VariableDeclaratorInit
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *assertStatement = nullptr;
static es2panda_AstNode *variableDeclaration = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string("function main() { \nlet a = 5;\n assert(a == 5);\n  }");

static void FindVariableDeclarationLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindVariableDeclarationLet);
        return;
    }
    variableDeclaration = ast;
}

static void FindAssertStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsAssertStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindAssertStatementLet);
        return;
    }
    assertStatement = ast;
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
 *  Test the CreateAssertStatementHandle scene contents
 */
static bool CreateAssertStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindAssertStatementLet);
    g_impl->AstNodeIterateConst(context, ast, FindVariableDeclarationLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || assertStatement == nullptr) {
        return false;
    }
    size_t n = 0;
    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    auto mainStatements = g_impl->BlockStatementStatements(context, mainFuncBody, &n);
    auto assertStatementTest = g_impl->AssertStatementTest(context, mainStatements[1]);

    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("x"));
    auto declarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent,
        g_impl->VariableDeclaratorInit(
            context, g_impl->VariableDeclarationDeclaratorsConst(context, variableDeclaration, &n)[0]));
    auto declaration = g_impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

    es2panda_AstNode *assertIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("x"));
    g_impl->BinaryExpressionSetLeft(context, assertStatementTest, assertIdent);
    es2panda_AstNode *assert = g_impl->CreateAssertStatement(context, assertStatementTest, nullptr);

    es2panda_AstNode *Statement[2] = {declaration, assert};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, Statement, 2U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindAssertStatementLet);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("assert(((x) == (5)))") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the UpdateAssertStatementHandle scene contents
 */
static bool UpdateAssertStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindAssertStatementLet);
    g_impl->AstNodeIterateConst(context, ast, FindVariableDeclarationLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || assertStatement == nullptr || variableDeclaration == nullptr) {
        return false;
    }
    size_t n = 0;
    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    auto mainStatements = g_impl->BlockStatementStatements(context, mainFuncBody, &n);
    auto assertStatementTest = g_impl->AssertStatementTest(context, mainStatements[1]);
    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("y"));
    auto declarator = g_impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent,
        g_impl->VariableDeclaratorInit(
            context, g_impl->VariableDeclarationDeclaratorsConst(context, variableDeclaration, &n)[0]));
    auto declaration = g_impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
    es2panda_AstNode *leftAssertIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("y"));
    es2panda_AstNode *Message = g_impl->CreateStringLiteral1(context, const_cast<char *>("y must be positive"));
    g_impl->BinaryExpressionSetLeft(context, assertStatementTest, leftAssertIdent);
    es2panda_AstNode *assert = g_impl->UpdateAssertStatement(context, assertStatement, assertStatementTest, Message);
    es2panda_AstNode *Statement[2] = {declaration, assert};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, Statement, 2U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindAssertStatementLet);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("assert(((y) == (5)))") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }
    es2panda_AstNode *statement = g_impl->AssertStatementTest(context, assertStatement);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, statement), "((y) == (5))") == 0)) {
        return false;
    }
    const es2panda_AstNode *statementConst = g_impl->AssertStatementTestConst(context, assertStatement);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(statementConst)),
                 "((y) == (5))") == 0)) {
        return false;
    }
    const es2panda_AstNode *secondConst = g_impl->AssertStatementSecondConst(context, assertStatement);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(secondConst)),
                 g_impl->AstNodeDumpEtsSrcConst(context, Message)) == 0)) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (!CreateAssertStatementHandle(context, ast)) {
        return false;
    }
    if (!UpdateAssertStatementHandle(context, ast)) {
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