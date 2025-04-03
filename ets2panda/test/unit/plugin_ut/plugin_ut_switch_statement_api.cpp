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
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateBlockStatement
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   CreateSwitchCaseStatement
 *   CreateSwitchStatement
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   IsSwitchCaseStatement
 *   IsSwitchStatement
 *   IsVariableDeclaration
 *   SwitchCaseStatementConsequentConst
 *   SwitchCaseStatementTest
 *   SwitchCaseStatementTestConst
 *   SwitchStatementCases
 *   SwitchStatementCasesConst
 *   SwitchStatementDiscriminant
 *   SwitchStatementDiscriminantConst
 *   UpdateSwitchCaseStatement
 *   UpdateSwitchStatement
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *switchStatement = nullptr;
static es2panda_AstNode *switchCaseStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
    let a = 5;
    switch (a) {
        case 1: {
            let b = 10;
            break;
        }
    }
})");

static void FindSwitchStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsSwitchStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindSwitchStatementLet);
        return;
    }
    switchStatement = ast;
}

static void FindSwitchCaseStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsSwitchCaseStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindSwitchCaseStatementLet);
        return;
    }
    switchCaseStatement = ast;
}

/*
 *  Test the CreateSwitchStatement scene contents
 */
es2panda_AstNode *CreateSwitchStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclaration(ast)) {
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(g_ctx, 5);
        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, declarator);
        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        return variableDecl;
    }

    if (g_impl->IsSwitchStatement(ast)) {
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(g_ctx, 42);
        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("type"));
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

        es2panda_AstNode *blockState = g_impl->CreateBlockStatement(g_ctx, &variableDecl, 1);
        es2panda_AstNode *testNumber = g_impl->CreateNumberLiteral(g_ctx, 5);
        es2panda_AstNode *switchCaseState = g_impl->CreateSwitchCaseStatement(g_ctx, testNumber, &blockState, 1);
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *switchState = g_impl->CreateSwitchStatement(g_ctx, ident, &switchCaseState, 1);

        g_impl->AstNodeSetParent(g_ctx, numberLiteral, declarator);
        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, blockState);
        g_impl->AstNodeSetParent(g_ctx, testNumber, switchCaseState);
        g_impl->AstNodeSetParent(g_ctx, blockState, switchCaseState);
        g_impl->AstNodeSetParent(g_ctx, ident, switchState);
        g_impl->AstNodeSetParent(g_ctx, switchCaseState, switchState);
        return switchState;
    }
    return ast;
}

/*
 *  Test the UpdateSwitchStatement scene contents
 */
es2panda_AstNode *UpdateSwitchStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclaration(ast)) {
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(g_ctx, 5);
        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("c"));
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, declarator);
        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        return variableDecl;
    }

    if (g_impl->IsSwitchStatement(ast)) {
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(g_ctx, 42);
        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateType"));
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

        es2panda_AstNode *blockState = g_impl->CreateBlockStatement(g_ctx, &variableDecl, 1);
        es2panda_AstNode *testNumber = g_impl->CreateNumberLiteral(g_ctx, 5);
        es2panda_AstNode *switchCaseState = g_impl->UpdateSwitchCaseStatement(g_ctx, ast, testNumber, &blockState, 1);
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("c"));
        es2panda_AstNode *switchState = g_impl->UpdateSwitchStatement(g_ctx, ast, ident, &switchCaseState, 1);

        g_impl->AstNodeSetParent(g_ctx, numberLiteral, declarator);
        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, blockState);
        g_impl->AstNodeSetParent(g_ctx, testNumber, switchCaseState);
        g_impl->AstNodeSetParent(g_ctx, blockState, switchCaseState);
        g_impl->AstNodeSetParent(g_ctx, ident, switchState);
        g_impl->AstNodeSetParent(g_ctx, switchCaseState, switchState);
        return switchState;
    }
    return ast;
}

// /*
//  *  Test the content of the StatsSwitchStatement scene property
//  */
static bool StatsSwitchStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *test = g_impl->SwitchCaseStatementTest(context, switchCaseStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, test), "5") != 0) {
        return false;
    }

    size_t len = 0;
    es2panda_AstNode **consequentConst = g_impl->SwitchCaseStatementConsequentConst(context, switchCaseStatement, &len);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *consequentConst), "let updateType = 42;") != 0) {
        return false;
    }

    const es2panda_AstNode *testConst = g_impl->SwitchCaseStatementTestConst(context, switchCaseStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(testConst)), "5") != 0) {
        return false;
    }

    const es2panda_AstNode *discriminantConst = g_impl->SwitchStatementDiscriminantConst(context, switchStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(discriminantConst)), "c") != 0) {
        return false;
    }

    es2panda_AstNode *discriminant = g_impl->SwitchStatementDiscriminant(context, switchStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, discriminant), "c") != 0) {
        return false;
    }

    es2panda_AstNode **casesConst = g_impl->SwitchStatementCasesConst(context, switchStatement, &len);
    std::string caseConstStr(g_impl->AstNodeDumpEtsSrcConst(context, *casesConst));
    if (caseConstStr.find("let updateType = 42;") == std::string::npos) {
        std::cout << "Fail to find cases statement value." << std::endl;
        return false;
    }

    es2panda_AstNode **cases = g_impl->SwitchStatementCases(context, switchStatement, &len);
    std::string caseStr(g_impl->AstNodeDumpEtsSrcConst(context, *cases));
    if (caseStr.find("let updateType = 42;") == std::string::npos) {
        std::cout << "Fail to find cases statement value." << std::endl;
        return false;
    }

    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateSwitchStatementHandle,
                                                const_cast<char *>("CreateSwitchStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindSwitchStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindSwitchCaseStatementLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("let type = 42;") == std::string::npos) {
        std::cout << "Fail to find create statement value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateSwitchStatementHandle,
                                                const_cast<char *>("UpdateSwitchStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindSwitchStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindSwitchCaseStatementLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("let updateType = 42;") == std::string::npos) {
        std::cout << "Fail to find update statement value." << std::endl;
        return false;
    }

    if (!StatsSwitchStatementHandle(context, ast)) {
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