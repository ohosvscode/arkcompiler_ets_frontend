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
#include <iostream>
#include <ostream>
#include <string>
#include <cstring>
#include <string_view>
#include "../plugin/util.h"
#include "os/library_loader.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeSetParent
 * AstNodeTransformChildrenRecursively
 * CreateBinaryExpression
 * CreateConfig
 * CreateContextFromString
 * CreateExpressionStatement
 * CreateIdentifier1
 * CreateMemberExpression
 * CreateNumberLiteral
 * CreateSuperExpression
 * DestroyConfig
 * IsExpressionStatement
 * IsSuperExpression
 * UpdateBinaryExpression
 * UpdateExpressionStatement
 * UpdateIdentifier1
 * UpdateMemberExpression
 * UpdateNumberLiteral
 * UpdateSuperExpression
 */

static std::string source = R"(
class Base {
    get property(): number { return 1 }
    set property(p: number) { }
    field = 1234
}
class Derived extends Base {
    get property(): number { return super.property }
    set property(p: number) { super.property == 666 }
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *expressionStatement = nullptr;
static es2panda_AstNode *superExpression = nullptr;

static void FindExpressionStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsExpressionStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindExpressionStatementLet);
        return;
    }
    expressionStatement = ast;
}

static void FindSuperExpressionLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsSuperExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindSuperExpressionLet);
        return;
    }
    superExpression = ast;
}

/*
 * Test the CreateSuperExpression scene contents
 */
es2panda_AstNode *CreateSuperExpressionHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsExpressionStatement(ast)) {
        es2panda_AstNode *superExpr = g_impl->CreateSuperExpression(g_ctx);
        es2panda_AstNode *proIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("property"));
        es2panda_AstNode *memberExpr = g_impl->CreateMemberExpression(
            g_ctx, superExpr, proIdent, Es2pandaMemberExpressionKind::MEMBER_EXPRESSION_KIND_NONE, false, false);

        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral(g_ctx, 222);
        es2panda_AstNode *binaryExpr = g_impl->CreateBinaryExpression(g_ctx, memberExpr, numberLiteral,
                                                                      Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_EQUAL);
        es2panda_AstNode *expressionState = g_impl->CreateExpressionStatement(g_ctx, binaryExpr);
        g_impl->AstNodeSetParent(g_ctx, superExpr, memberExpr);
        g_impl->AstNodeSetParent(g_ctx, proIdent, memberExpr);
        g_impl->AstNodeSetParent(g_ctx, memberExpr, binaryExpr);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, binaryExpr);
        g_impl->AstNodeSetParent(g_ctx, binaryExpr, expressionState);
        return expressionState;
    }
    return ast;
}

/*
 * Test the UpdateSuperExpression scene contents
 */
es2panda_AstNode *UpdateSuperExpressionHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsExpressionStatement(ast)) {
        es2panda_AstNode *superExpr = g_impl->UpdateSuperExpression(g_ctx, ast);
        es2panda_AstNode *proIdent = g_impl->UpdateIdentifier1(g_ctx, ast, const_cast<char *>("property"));
        es2panda_AstNode *memberExpr = g_impl->UpdateMemberExpression(
            g_ctx, ast, superExpr, proIdent, Es2pandaMemberExpressionKind::MEMBER_EXPRESSION_KIND_NONE, false, false);

        es2panda_AstNode *numberLiteral = g_impl->UpdateNumberLiteral(g_ctx, ast, 333);
        es2panda_AstNode *binaryExpr = g_impl->UpdateBinaryExpression(g_ctx, ast, memberExpr, numberLiteral,
                                                                      Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_EQUAL);
        es2panda_AstNode *expressionState = g_impl->UpdateExpressionStatement(g_ctx, ast, binaryExpr);
        g_impl->AstNodeSetParent(g_ctx, superExpr, memberExpr);
        g_impl->AstNodeSetParent(g_ctx, proIdent, memberExpr);
        g_impl->AstNodeSetParent(g_ctx, memberExpr, binaryExpr);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, binaryExpr);
        g_impl->AstNodeSetParent(g_ctx, binaryExpr, expressionState);
        return expressionState;
    }
    return ast;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateSuperExpressionHandle,
                                                const_cast<char *>("CreateSuperExpressionHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindExpressionStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindSuperExpressionLet);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("(super.property) == (222)") == std::string::npos) {
        std::cout << "Fail to find super expression value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateSuperExpressionHandle,
                                                const_cast<char *>("UpdateSuperExpressionHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindExpressionStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindSuperExpressionLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("(super.property) == (333)") == std::string::npos) {
        std::cout << "Fail to find super expression value." << std::endl;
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