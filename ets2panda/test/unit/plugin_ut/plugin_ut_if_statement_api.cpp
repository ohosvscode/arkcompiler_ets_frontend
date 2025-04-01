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
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeRebind
 *   AstNodeRecheck
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   ContextState
 *   CreateBinaryExpression
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateIfStatement
 *   CreateNumberLiteral1
 *   DestroyConfig
 *   DestroyContext
 *   IfStatementAlternate
 *   IfStatementAlternateConst
 *   IfStatementConsequent
 *   IfStatementConsequentConst
 *   IfStatementTest
 *   IfStatementTestConst
 *   IsIfStatement
 *   ProceedToState
 *   UpdateIfStatement
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *ifStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
let a = 1;
if (a === 1) {
    let b = 2;
}
else {
    let c = 3;
}
})");

static void FindIfStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsIfStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindIfStatementLet);
        return;
    }
    ifStatement = ast;
}

/*
 *  Test the CreateIfStatement scene contents
 */
es2panda_AstNode *CreateIfStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsIfStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *testBinary = g_impl->CreateBinaryExpression(
            g_ctx, ident, numberLiteral, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_STRICT_EQUAL);
        g_impl->AstNodeSetParent(g_ctx, ident, testBinary);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, testBinary);
        auto ifstate = g_impl->CreateIfStatement(g_ctx, testBinary, g_impl->IfStatementConsequent(g_ctx, ast),
                                                 g_impl->IfStatementAlternate(g_ctx, ast));
        g_impl->AstNodeSetParent(g_ctx, testBinary, ifstate);
        return ifstate;
    }
    return ast;
}

/*
 *  Test the UpdateIfStatement scene contents
 */
es2panda_AstNode *UpdateIfStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsIfStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral1(g_ctx, 3);
        es2panda_AstNode *testBinary = g_impl->CreateBinaryExpression(
            g_ctx, ident, numberLiteral, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_STRICT_EQUAL);
        g_impl->AstNodeSetParent(g_ctx, ident, testBinary);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, testBinary);
        auto ifstate = g_impl->UpdateIfStatement(g_ctx, ast, testBinary, g_impl->IfStatementConsequent(g_ctx, ast),
                                                 g_impl->IfStatementAlternate(g_ctx, ast));
        g_impl->AstNodeSetParent(g_ctx, testBinary, ifstate);
        return ifstate;
    }
    return ast;
}

/*
 *  Test the content of the StatsIfStatement scene property
 */
static bool StatsIfStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *test = g_impl->IfStatementTest(context, ifStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, test), "((a) === (3))") != 0) {
        return false;
    }

    es2panda_AstNode *consequent = g_impl->IfStatementConsequent(context, ifStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, consequent), "let b = 2;") != 0) {
        return false;
    }

    es2panda_AstNode *alternate = g_impl->IfStatementAlternate(context, ifStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, alternate), "let c = 3;") != 0) {
        return false;
    }

    const es2panda_AstNode *testConst = g_impl->IfStatementTestConst(context, ifStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(testConst)), "((a) === (3))") !=
        0) {
        return false;
    }

    const es2panda_AstNode *consequentConst = g_impl->IfStatementConsequentConst(context, ifStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(consequentConst)),
               "let b = 2;") != 0) {
        return false;
    }

    const es2panda_AstNode *alternateConst = g_impl->IfStatementAlternateConst(context, ifStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(alternateConst)), "let c = 3;") !=
        0) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateIfStatementHandle,
                                                const_cast<char *>("CreateIfStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindIfStatementLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("((a) === (2))") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateIfStatementHandle,
                                                const_cast<char *>("UpdateIfStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindIfStatementLet);

    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("((a) === (3))") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    if (!StatsIfStatementHandle(context, ast)) {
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