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
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN
/* *
 * Covered C API List:
 * CreateConditionalExpression
 * UpdateConditionalExpression
 * ConditionalExpressionTestConst
 * ConditionalExpressionTest
 * ConditionalExpressionSetTest
 * ConditionalExpressionConsequentConst
 * ConditionalExpressionConsequent
 * ConditionalExpressionSetConsequent
 * ConditionalExpressionAlternateConst
 * ConditionalExpressionAlternate
 * ConditionalExpressionSetAlternate
 * CreateConfig
 * CreateContextFromString
 * ProgramAst
 * ContextProgram
 * AstNodeDumpJSONConst
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeTransformChildrenRecursively
 * AstNodeSetParent
 * DestroyConfig
 * IsConditionalExpression
 * CreateBinaryExpression
 * CreateNumberLiteral1
 * GetImpl
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_conditionalExpression = nullptr;
static auto g_source = std::string("let result = 1 > 2 ? 3 : 4;");

enum ENUM_OPERATOR {
    OPERATOR_NONE = 0,
    OPERATOR_CREATE,
    OPERATOR_UPDATE,
};

static ENUM_OPERATOR g_label = OPERATOR_NONE;
static void FindConditionalExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsConditionalExpression(ast)) {
        g_conditionalExpression = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindConditionalExpression);
}

/*
 * Test conditional expression CAPIs besides create and update
 */
static bool Check(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (g_impl->ConditionalExpressionTestConst(context, g_conditionalExpression) !=
        g_impl->ConditionalExpressionTest(context, g_conditionalExpression)) {
        std::cerr << "ConditionalExpressionTestConst and ConditionalExpressionTest not equal!" << std::endl;
        return false;
    }
    if (g_impl->ConditionalExpressionConsequentConst(context, g_conditionalExpression) !=
        g_impl->ConditionalExpressionConsequent(context, g_conditionalExpression)) {
        std::cerr << "ConditionalExpressionConsequentConst and ConditionalExpressionConsequent not equal!" << std::endl;
        return false;
    }
    if (g_impl->ConditionalExpressionAlternateConst(context, g_conditionalExpression) !=
        g_impl->ConditionalExpressionAlternate(context, g_conditionalExpression)) {
        std::cerr << "ConditionalExpressionAlternateConst and ConditionalExpressionAlternate not equal!" << std::endl;
    }
    return true;
}

es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsConditionalExpression(ast)) {
        if (g_label == OPERATOR_CREATE) {
            es2panda_AstNode *newTest = g_impl->CreateBinaryExpression(g_ctx, g_impl->CreateNumberLiteral1(g_ctx, 5),
                                                                       g_impl->CreateNumberLiteral1(g_ctx, 6),
                                                                       TOKEN_TYPE_PUNCTUATOR_GREATER_THAN);
            es2panda_AstNode *newConsequent = g_impl->CreateNumberLiteral1(g_ctx, 7);
            es2panda_AstNode *newAlternate = g_impl->CreateNumberLiteral1(g_ctx, 8);
            es2panda_AstNode *newConditionalExpression =
                g_impl->CreateConditionalExpression(g_ctx, newTest, newConsequent, newAlternate);
            g_impl->AstNodeSetParent(g_ctx, newTest, newConditionalExpression);
            g_impl->AstNodeSetParent(g_ctx, newConsequent, newConditionalExpression);
            g_impl->AstNodeSetParent(g_ctx, newAlternate, newConditionalExpression);
            g_impl->ConditionalExpressionSetTest(g_ctx, newConditionalExpression, newTest);
            g_impl->ConditionalExpressionSetConsequent(g_ctx, newConditionalExpression, newConsequent);
            g_impl->ConditionalExpressionSetAlternate(g_ctx, newConditionalExpression, newAlternate);
            return newConditionalExpression;
        } else if (g_label == OPERATOR_UPDATE) {
            es2panda_AstNode *newTest = g_impl->CreateBinaryExpression(g_ctx, g_impl->CreateNumberLiteral1(g_ctx, 9),
                                                                       g_impl->CreateNumberLiteral1(g_ctx, 10),
                                                                       TOKEN_TYPE_PUNCTUATOR_GREATER_THAN);
            es2panda_AstNode *newConsequent = g_impl->CreateNumberLiteral1(g_ctx, 11);
            es2panda_AstNode *newAlternate = g_impl->CreateNumberLiteral1(g_ctx, 12);
            es2panda_AstNode *newConditionalExpression =
                g_impl->UpdateConditionalExpression(g_ctx, ast, newTest, newConsequent, newAlternate);
            g_impl->AstNodeSetParent(g_ctx, newTest, newConditionalExpression);
            g_impl->AstNodeSetParent(g_ctx, newConsequent, newConditionalExpression);
            g_impl->AstNodeSetParent(g_ctx, newAlternate, newConditionalExpression);
            g_impl->ConditionalExpressionSetTest(g_ctx, newConditionalExpression, newTest);
            g_impl->ConditionalExpressionSetConsequent(g_ctx, newConditionalExpression, newConsequent);
            g_impl->ConditionalExpressionSetAlternate(g_ctx, newConditionalExpression, newAlternate);
            return newConditionalExpression;
        }
    }

    return ast;
}

/*
 * test create conditional expression
 * "let result = 1 > 2 ? 3 : 4;" is changed to "let result = 5 > 6 ? 7 : 8;"
 */
static bool CreateConditionalExpressionHandle(es2panda_AstNode *ast)
{
    g_label = OPERATOR_CREATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("let result = (((5) > (6)) ? 7 : 8)");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to create conditional expression." << std::endl;
        return false;
    }
    return true;
}

/*
 * update conditional expression
 * "let result = 5 > 6 ? 7 : 8" is changed to "let result = (((9) > (10)) ? 11 : 12)")"
 */
static bool UpdateConditionalExpressionHandle(es2panda_AstNode *ast)
{
    if (!g_conditionalExpression) {
        std::cerr << "g_conditionalExpression not found!" << std::endl;
        return false;
    }
    g_label = OPERATOR_UPDATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));

    std::string expectedStr("let result = (((9) > (10)) ? 11 : 12)");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update conditional expression." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

static bool ConditionalExpressionHandler(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindConditionalExpression);
    if (!g_conditionalExpression) {
        std::cerr << "g_conditionalExpression not found!" << std::endl;
        return false;
    }
    if (!Check(context, ast)) {
        return false;
    }
    if (!CreateConditionalExpressionHandle(ast)) {
        return false;
    }
    if (!UpdateConditionalExpressionHandle(ast)) {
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

    g_ctx = g_impl->CreateContextFromString(config, g_source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ConditionalExpressionHandler);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND