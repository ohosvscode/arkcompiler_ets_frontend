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
 *   CreateAssignmentExpression
 *   CreateBinaryExpression
 *   CreateConfig
 *   CreateContextFromString
 *   CreateForUpdateStatement
 *   CreateIdentifier1
 *   CreateNumberLiteral1
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   ForUpdateStatementBody
 *   ForUpdateStatementBodyConst
 *   ForUpdateStatementInit
 *   ForUpdateStatementInitConst
 *   ForUpdateStatementTest
 *   ForUpdateStatementTestConst
 *   ForUpdateStatementUpdate
 *   ForUpdateStatementUpdateConst
 *   IsForUpdateStatement
 *   UpdateForUpdateStatement
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *forUpdateStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function foo(): void {
    let length = 10;
    for (let i = 0; i < (length - 2); i += 3) {
        let x = 1;
}
})");

static void FindForUpdateStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsForUpdateStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindForUpdateStatementLet);
        return;
    }
    forUpdateStatement = ast;
}

/*
 *  Test the CreateForUpdateStatement scene contents
 */
es2panda_AstNode *CreateForUpdateStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsForUpdateStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *number = g_impl->CreateNumberLiteral1(g_ctx, 1);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, ident, number);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

        es2panda_AstNode *value = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("length"));
        es2panda_AstNode *zero = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *leftTestBinary =
            g_impl->CreateBinaryExpression(g_ctx, value, zero, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS);
        es2panda_AstNode *rightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *testBinary = g_impl->CreateBinaryExpression(
            g_ctx, rightIdent, leftTestBinary, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_LESS_THAN);

        es2panda_AstNode *rightNumber = g_impl->CreateNumberLiteral1(g_ctx, 3);
        es2panda_AstNode *assRightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *assignmentExpr = g_impl->CreateAssignmentExpression(
            g_ctx, assRightIdent, rightNumber, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_EQUAL);

        es2panda_AstNode *forUpdateBody = g_impl->ForUpdateStatementBody(g_ctx, ast);

        es2panda_AstNode *forUpdateState =
            g_impl->CreateForUpdateStatement(g_ctx, variableDecl, testBinary, assignmentExpr, forUpdateBody);

        g_impl->AstNodeSetParent(g_ctx, ident, declarator);
        g_impl->AstNodeSetParent(g_ctx, number, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, value, leftTestBinary);
        g_impl->AstNodeSetParent(g_ctx, zero, leftTestBinary);
        g_impl->AstNodeSetParent(g_ctx, assRightIdent, testBinary);
        g_impl->AstNodeSetParent(g_ctx, leftTestBinary, testBinary);
        g_impl->AstNodeSetParent(g_ctx, rightIdent, assignmentExpr);
        g_impl->AstNodeSetParent(g_ctx, rightNumber, assignmentExpr);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forUpdateState);
        g_impl->AstNodeSetParent(g_ctx, testBinary, forUpdateState);
        g_impl->AstNodeSetParent(g_ctx, assignmentExpr, forUpdateState);
        g_impl->AstNodeSetParent(g_ctx, forUpdateBody, forUpdateState);
        return forUpdateState;
    }
    return ast;
}

/*
 *  Test the UpdateForUpdateStatement scene contents
 */
es2panda_AstNode *UpdateForUpdateStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsForUpdateStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *number = g_impl->CreateNumberLiteral1(g_ctx, 1);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, ident, number);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

        es2panda_AstNode *value = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("length"));
        es2panda_AstNode *zero = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *leftTestBinary =
            g_impl->CreateBinaryExpression(g_ctx, value, zero, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS);
        es2panda_AstNode *rightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *testBinary = g_impl->CreateBinaryExpression(
            g_ctx, rightIdent, leftTestBinary, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_LESS_THAN);

        es2panda_AstNode *rightNumber = g_impl->CreateNumberLiteral1(g_ctx, 3);
        es2panda_AstNode *assRightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *assignmentExpr = g_impl->CreateAssignmentExpression(
            g_ctx, assRightIdent, rightNumber, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_EQUAL);

        es2panda_AstNode *forUpdateBody = g_impl->ForUpdateStatementBody(g_ctx, ast);

        es2panda_AstNode *forUpdateState =
            g_impl->UpdateForUpdateStatement(g_ctx, ast, variableDecl, testBinary, assignmentExpr, forUpdateBody);

        g_impl->AstNodeSetParent(g_ctx, ident, declarator);
        g_impl->AstNodeSetParent(g_ctx, number, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, value, leftTestBinary);
        g_impl->AstNodeSetParent(g_ctx, zero, leftTestBinary);
        g_impl->AstNodeSetParent(g_ctx, assRightIdent, testBinary);
        g_impl->AstNodeSetParent(g_ctx, leftTestBinary, testBinary);
        g_impl->AstNodeSetParent(g_ctx, rightIdent, assignmentExpr);
        g_impl->AstNodeSetParent(g_ctx, rightNumber, assignmentExpr);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forUpdateState);
        g_impl->AstNodeSetParent(g_ctx, testBinary, forUpdateState);
        g_impl->AstNodeSetParent(g_ctx, assignmentExpr, forUpdateState);
        g_impl->AstNodeSetParent(g_ctx, forUpdateBody, forUpdateState);
        return forUpdateState;
    }
    return ast;
}

/*
 *  Test the content of the UpdateForUpdateStatement scene property
 */
static bool StatsUpdateForUpdateStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *forUpdateInit = g_impl->ForUpdateStatementInit(context, forUpdateStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, forUpdateInit), "let b = 1") != 0) {
        return false;
    }

    const es2panda_AstNode *forUpdateInitConst = g_impl->ForUpdateStatementInitConst(context, forUpdateStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(forUpdateInitConst)),
               "let b = 1") != 0) {
        return false;
    }

    es2panda_AstNode *forUpdateTest = g_impl->ForUpdateStatementTest(context, forUpdateStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, forUpdateTest), "((b) < (((length) - (2))))") != 0) {
        return false;
    }

    const es2panda_AstNode *forUpdateTestConst = g_impl->ForUpdateStatementTestConst(context, forUpdateStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(forUpdateTestConst)),
               "((b) < (((length) - (2))))") != 0) {
        return false;
    }

    es2panda_AstNode *forUpdateUpdate = g_impl->ForUpdateStatementUpdate(context, forUpdateStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, forUpdateUpdate), "b += 3") != 0) {
        return false;
    }

    const es2panda_AstNode *forUpdateUpdateConst = g_impl->ForUpdateStatementUpdateConst(context, forUpdateStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(forUpdateUpdateConst)),
               "b += 3") != 0) {
        return false;
    }

    es2panda_AstNode *forUpdatebody = g_impl->ForUpdateStatementBody(context, forUpdateStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, forUpdatebody), "let x = 1;") != 0) {
        return false;
    }

    const es2panda_AstNode *forUpdatebodyConst = g_impl->ForUpdateStatementBodyConst(context, forUpdateStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(forUpdatebodyConst)),
               "let x = 1;") != 0) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateForUpdateStatementHandle,
                                                const_cast<char *>("CreateForUpdateStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindForUpdateStatementLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("let a = 1;((a) < (((length) - (2))));a += 3") == std::string::npos) {
        std::cout << "Fail to find create statement value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateForUpdateStatementHandle,
                                                const_cast<char *>("UpdateForUpdateStatementHandle"));
    g_impl->AstNodeIterateConst(context, ast, FindForUpdateStatementLet);

    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("let b = 1;((b) < (((length) - (2))));b += 3") == std::string::npos) {
        std::cout << "Fail to find update statement value." << std::endl;
        return false;
    }

    if (!StatsUpdateForUpdateStatementHandle(context, ast)) {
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