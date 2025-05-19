/* *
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
 * AllocMemory
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeSetParent
 * AstNodeTransformChildrenRecursively
 * CreateAssignmentExpression
 * CreateConfig
 * CreateContextFromString
 * CreateForUpdateStatement
 * CreateIdentifier1
 * CreateNumberLiteral
 * CreateSequenceExpression
 * CreateUpdateExpression
 * DestroyConfig
 * ForUpdateStatementBody
 * ForUpdateStatementInit
 * ForUpdateStatementTest
 * IsForUpdateStatement
 * IsSequenceExpression
 * SequenceExpressionSequence
 * SequenceExpressionSequenceConst
 * UpdateSequenceExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *sequenceExpression = nullptr;
static es2panda_AstNode *forUpdateStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
for (let i = 0, j = 0; i < 10; ++i, j += 2) { }
)");

static void FindSequenceExpressionLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsSequenceExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindSequenceExpressionLet);
        return;
    }
    sequenceExpression = ast;
}

static void FindForUpdateStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsForUpdateStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindSequenceExpressionLet);
        return;
    }
    forUpdateStatement = ast;
}

/*
 * Test the CreateSequenceExpression scene contents
 */
es2panda_AstNode *CreateSequenceExpressionHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsForUpdateStatement(ast)) {
        es2panda_AstNode *forInit = g_impl->ForUpdateStatementInit(g_ctx, ast);
        es2panda_AstNode *forTest = g_impl->ForUpdateStatementTest(g_ctx, ast);
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("i"));
        es2panda_AstNode *updateExpr =
            g_impl->CreateUpdateExpression(g_ctx, ident, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS_MINUS, true);
        es2panda_AstNode *ident2 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("j"));
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(g_ctx, 2);
        es2panda_AstNode *assignment = g_impl->CreateAssignmentExpression(
            g_ctx, ident2, numberLiteral, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS_EQUAL);
        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 2, sizeof(es2panda_AstNode *)));
        properties[0] = updateExpr;
        properties[1] = assignment;
        es2panda_AstNode *sequence = g_impl->CreateSequenceExpression(g_ctx, properties, 2);
        es2panda_AstNode *forbody = g_impl->ForUpdateStatementBody(g_ctx, ast);
        es2panda_AstNode *forStatement = g_impl->CreateForUpdateStatement(g_ctx, forInit, forTest, sequence, forbody);
        g_impl->AstNodeSetParent(g_ctx, ident, updateExpr);
        g_impl->AstNodeSetParent(g_ctx, ident2, assignment);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, assignment);
        g_impl->AstNodeSetParent(g_ctx, updateExpr, sequence);
        g_impl->AstNodeSetParent(g_ctx, assignment, sequence);
        g_impl->AstNodeSetParent(g_ctx, forInit, forStatement);
        g_impl->AstNodeSetParent(g_ctx, forTest, forStatement);
        g_impl->AstNodeSetParent(g_ctx, forbody, forStatement);
        g_impl->AstNodeSetParent(g_ctx, sequence, forStatement);
        return forStatement;
    }
    return ast;
}

/*
 * Test the UpdateSequenceExpression scene contents
 */
es2panda_AstNode *UpdateSequenceExpressionHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsForUpdateStatement(ast)) {
        es2panda_AstNode *forInit = g_impl->ForUpdateStatementInit(g_ctx, ast);
        es2panda_AstNode *forTest = g_impl->ForUpdateStatementTest(g_ctx, ast);
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("i"));
        es2panda_AstNode *updateExpr =
            g_impl->CreateUpdateExpression(g_ctx, ident, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_PLUS, true);
        es2panda_AstNode *ident2 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("j"));
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(g_ctx, 5);
        es2panda_AstNode *assignment = g_impl->CreateAssignmentExpression(
            g_ctx, ident2, numberLiteral, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_EQUAL);
        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 2, sizeof(es2panda_AstNode *)));
        properties[0] = updateExpr;
        properties[1] = assignment;
        es2panda_AstNode *sequence = g_impl->UpdateSequenceExpression(g_ctx, ast, properties, 2);
        es2panda_AstNode *forbody = g_impl->ForUpdateStatementBody(g_ctx, ast);
        es2panda_AstNode *forStatement = g_impl->CreateForUpdateStatement(g_ctx, forInit, forTest, sequence, forbody);
        g_impl->AstNodeSetParent(g_ctx, ident, updateExpr);
        g_impl->AstNodeSetParent(g_ctx, ident2, assignment);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, assignment);
        g_impl->AstNodeSetParent(g_ctx, updateExpr, sequence);
        g_impl->AstNodeSetParent(g_ctx, assignment, sequence);
        g_impl->AstNodeSetParent(g_ctx, forInit, forStatement);
        g_impl->AstNodeSetParent(g_ctx, forTest, forStatement);
        g_impl->AstNodeSetParent(g_ctx, forbody, forStatement);
        g_impl->AstNodeSetParent(g_ctx, sequence, forStatement);
        return forStatement;
    }
    return ast;
}

/*
 * Test the content of the StatsSequenceExpression scene property
 */
static bool StatsSequenceExpressionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    size_t returnTypeLen = 0;
    es2panda_AstNode **sequence = g_impl->SequenceExpressionSequence(context, sequenceExpression, &returnTypeLen);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *sequence), "(++i)") != 0) {
        return false;
    }

    es2panda_AstNode **sequenceConst =
        g_impl->SequenceExpressionSequenceConst(context, sequenceExpression, &returnTypeLen);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *sequenceConst), "(++i)") != 0) {
        return false;
    }

    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateSequenceExpressionHandle,
                                                const_cast<char *>("CreateSequenceExpressionHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindSequenceExpressionLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindForUpdateStatementLet);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("(--i), j -= 2") == std::string::npos) {
        std::cout << "Fail to find create sequence value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateSequenceExpressionHandle,
                                                const_cast<char *>("UpdateSequenceExpressionHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindSequenceExpressionLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindForUpdateStatementLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("(++i), j += 5)") == std::string::npos) {
        std::cout << "Fail to find update sequence value." << std::endl;
        return false;
    }

    if (!StatsSequenceExpressionHandle(context, ast)) {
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