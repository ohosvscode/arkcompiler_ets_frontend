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
 *   BreakStatementIdent
 *   BreakStatementIdentConst
 *   BreakStatementSetTarget
 *   BreakStatementTargetConst
 *   CreateBinaryExpression
 *   CreateBooleanLiteral
 *   CreateBreakStatement1
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateIfStatement
 *   CreateLabelledStatement
 *   CreateNumberLiteral1
 *   CreateWhileStatement
 *   DestroyConfig
 *   IsBreakStatement
 *   IsLabelledStatement
 *   UpdateBreakStatement1
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *breakStatement = nullptr;
static es2panda_AstNode *labelledStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
    let a = 5;
    loop: while (true) {
        if (a > 10) {
            break loop;
        }
        a++;
    }
    console.log(a);
}
)");

static void FindBreakStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsBreakStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindBreakStatementLet);
        return;
    }
    breakStatement = ast;
}

static void FindLabelledStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsLabelledStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);
        return;
    }
    labelledStatement = ast;
}

/*
 *  Test the CreateBreakStatement scene contents
 */
es2panda_AstNode *CreateBreakStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsLabelledStatement(ast)) {
        es2panda_AstNode *breakIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newLoop"));
        es2panda_AstNode *labelledIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newLoop"));
        es2panda_AstNode *boolean = g_impl->CreateBooleanLiteral(g_ctx, true);
        es2panda_AstNode *value = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *zero = g_impl->CreateNumberLiteral1(g_ctx, 10);
        es2panda_AstNode *testBinary =
            g_impl->CreateBinaryExpression(g_ctx, value, zero, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_GREATER_THAN);
        es2panda_AstNode *breakState = g_impl->CreateBreakStatement1(g_ctx, breakIdent);
        es2panda_AstNode *ifState = g_impl->CreateIfStatement(g_ctx, testBinary, breakState, nullptr);
        es2panda_AstNode *whileState = g_impl->CreateWhileStatement(g_ctx, boolean, ifState);
        auto labelledstate = g_impl->CreateLabelledStatement(g_ctx, labelledIdent, whileState);

        g_impl->AstNodeSetParent(g_ctx, value, testBinary);
        g_impl->AstNodeSetParent(g_ctx, zero, testBinary);
        g_impl->AstNodeSetParent(g_ctx, testBinary, ifState);
        g_impl->AstNodeSetParent(g_ctx, breakIdent, breakState);
        g_impl->AstNodeSetParent(g_ctx, breakState, ifState);
        g_impl->AstNodeSetParent(g_ctx, ifState, whileState);
        g_impl->AstNodeSetParent(g_ctx, whileState, labelledstate);
        g_impl->AstNodeSetParent(g_ctx, labelledIdent, labelledstate);
        return labelledstate;
    }
    return ast;
}

/*
 *  Test the UpdateBreakStatement scene contents
 */
es2panda_AstNode *UpdateBreakStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsLabelledStatement(ast)) {
        es2panda_AstNode *breakIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateLoop"));
        es2panda_AstNode *labelledIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateLoop"));
        es2panda_AstNode *boolean = g_impl->CreateBooleanLiteral(g_ctx, true);
        es2panda_AstNode *value = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *zero = g_impl->CreateNumberLiteral1(g_ctx, 10);
        es2panda_AstNode *testBinary =
            g_impl->CreateBinaryExpression(g_ctx, value, zero, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_GREATER_THAN);
        es2panda_AstNode *breakState = g_impl->UpdateBreakStatement1(g_ctx, ast, breakIdent);
        es2panda_AstNode *ifState = g_impl->CreateIfStatement(g_ctx, testBinary, breakState, nullptr);
        es2panda_AstNode *whileState = g_impl->CreateWhileStatement(g_ctx, boolean, ifState);
        auto labelledstate = g_impl->CreateLabelledStatement(g_ctx, labelledIdent, whileState);

        g_impl->AstNodeSetParent(g_ctx, value, testBinary);
        g_impl->AstNodeSetParent(g_ctx, zero, testBinary);
        g_impl->AstNodeSetParent(g_ctx, testBinary, ifState);
        g_impl->AstNodeSetParent(g_ctx, breakIdent, breakState);
        g_impl->AstNodeSetParent(g_ctx, breakState, ifState);
        g_impl->AstNodeSetParent(g_ctx, ifState, whileState);
        g_impl->AstNodeSetParent(g_ctx, whileState, labelledstate);
        g_impl->AstNodeSetParent(g_ctx, labelledIdent, labelledstate);
        return labelledstate;
    }
    return ast;
}

/*
 *  Test the content of the StatsBreakStatement scene property
 */
static bool StatsBreakStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *ident = g_impl->BreakStatementIdent(context, breakStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, ident), "updateLoop") != 0) {
        return false;
    }

    const es2panda_AstNode *identConst = g_impl->BreakStatementIdentConst(context, breakStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(identConst)), "updateLoop") !=
        0) {
        return false;
    }

    es2panda_AstNode *breakIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
    g_impl->BreakStatementSetTarget(context, breakStatement, breakIdent);
    const es2panda_AstNode *consequent = g_impl->BreakStatementTargetConst(context, breakStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(consequent)), "a") != 0) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateBreakStatementHandle,
                                                const_cast<char *>("CreateBreakStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindBreakStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("break newLoop;") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateBreakStatementHandle,
                                                const_cast<char *>("UpdateBreakStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindBreakStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("break updateLoop;") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    if (!StatsBreakStatementHandle(context, ast)) {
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