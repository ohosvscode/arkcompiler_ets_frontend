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
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * CreateCallExpression
 * CreateConfig
 * CreateContextFromString
 * CreateDirectEvalExpression
 * CreateExpressionStatement
 * CreateIdentifier1
 * DestroyConfig
 * IsDirectEvalExpression
 * UpdateDirectEvalExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *evalExpression = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
type ty = number;
)");

static void FindMethodDefinitionLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsDirectEvalExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMethodDefinitionLet);
        return;
    }
    evalExpression = ast;
}
/*
 * Test DirectEvalExpression Api
 */
static bool DirectEvalExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *typeParams = g_impl->CreateIdentifier1(context, const_cast<char *>("ty"));
    es2panda_AstNode *param1 = g_impl->CreateIdentifier1(context, const_cast<char *>("a"));
    es2panda_AstNode *param2 = g_impl->CreateIdentifier1(context, const_cast<char *>("b"));
    es2panda_AstNode *param3 = g_impl->CreateIdentifier1(context, const_cast<char *>("c"));
    es2panda_AstNode *params[] = {param1, param2, param3};
    size_t paramsLen = sizeof(params) / sizeof(params[0]);
    es2panda_AstNode *Func = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("bar"));
    es2panda_AstNode *callExpr = g_impl->CreateCallExpression(g_ctx, Func, nullptr, 0, nullptr, false, false);
    uint32_t parserStatus = 0;
    es2panda_AstNode *node =
        g_impl->CreateDirectEvalExpression(g_ctx, callExpr, params, paramsLen, typeParams, false, parserStatus);
    if (node == nullptr) {
        std::cerr << "Fail to create direct eval expression." << std::endl;
        return false;
    }

    es2panda_AstNode *exprStatement = g_impl->CreateExpressionStatement(g_ctx, node);
    AppendStatementToProgram(g_ctx, ast, exprStatement);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("bar") == std::string::npos) {
        return false;
    }
    es2panda_AstNode *newFunc = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Tun"));
    es2panda_AstNode *newCallExpr = g_impl->CreateCallExpression(g_ctx, newFunc, nullptr, 0, nullptr, false, false);
    es2panda_AstNode *newnode = g_impl->UpdateDirectEvalExpression(g_ctx, node, newCallExpr, params, paramsLen,
                                                                   typeParams, false, parserStatus);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindMethodDefinitionLet);
    if (evalExpression == nullptr) {
        std::cerr << "Fail to create method definition." << std::endl;
        return false;
    }
    es2panda_AstNode *newexprStatement = g_impl->CreateExpressionStatement(g_ctx, newnode);
    AppendStatementToProgram(g_ctx, ast, newexprStatement);
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("Tun") == std::string::npos) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, DirectEvalExpressionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND