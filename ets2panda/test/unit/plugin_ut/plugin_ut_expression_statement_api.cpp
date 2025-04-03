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
/*
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeDumpJSONConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSNewClassInstanceExpression
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart1
 *   CreateIdentifier1
 *   CreateStringLiteral1
 *   CreateThrowStatement
 *   DestroyConfig
 *   ExpressionStatementGetExpression
 *   ExpressionStatementGetExpressionConst
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsFunctionDeclaration
 *   IsThrowStatement
 *   ScriptFunctionId
 *   UpdateETSNewClassInstanceExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *expressionStatement = nullptr;
static es2panda_AstNode *throwStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
    let a = 5;
    a++;
    throw new Error("test");
})");

static void FindExpressionStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsExpressionStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindExpressionStatementLet);
        return;
    }
    expressionStatement = ast;
}

static void FindThrowStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsThrowStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindThrowStatementLet);
        return;
    }
    throwStatement = ast;
}

/*
 *  Test the CreateExpressionStatement scene contents
 */
es2panda_AstNode *CreateExpressionStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsExpressionStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *argument =
            g_impl->CreateUpdateExpression(g_ctx, ident, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS_MINUS, false);
        es2panda_AstNode *exprState = g_impl->CreateExpressionStatement(g_ctx, argument);
        g_impl->AstNodeSetParent(g_ctx, ident, argument);
        g_impl->AstNodeSetParent(g_ctx, argument, exprState);
        return exprState;
    }
    return ast;
}

/*
 *  Test the UpdateExpressionStatement scene contents
 */
es2panda_AstNode *UpdateExpressionStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsExpressionStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *argument =
            g_impl->CreateUpdateExpression(g_ctx, ident, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_PLUS, false);
        es2panda_AstNode *exprState = g_impl->UpdateExpressionStatement(g_ctx, ast, argument);
        g_impl->AstNodeSetParent(g_ctx, ident, argument);
        g_impl->AstNodeSetParent(g_ctx, argument, exprState);
        return exprState;
    }
    return ast;
}

/*
 *  Test the content of the ExpressionStatement scene property
 */
static bool StatsExpressionStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *expression = g_impl->ExpressionStatementGetExpression(context, expressionStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, expression), "(a++)") != 0) {
        return false;
    }

    const es2panda_AstNode *exprConst = g_impl->ExpressionStatementGetExpressionConst(context, expressionStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(exprConst)), "(a++)") != 0) {
        return false;
    }

    return true;
}

/*
 *  Test the CreateThrowStatement scene contents
 */
es2panda_AstNode *CreateThrowStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsThrowStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Error"));
        es2panda_AstNode *string = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("test"));
        es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart1(g_ctx, ident);
        es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, part);
        es2panda_AstNode *newExpr = g_impl->CreateETSNewClassInstanceExpression(g_ctx, reference, &string, 1);
        es2panda_AstNode *trowState = g_impl->CreateThrowStatement(g_ctx, newExpr);
        g_impl->AstNodeSetParent(g_ctx, ident, part);
        g_impl->AstNodeSetParent(g_ctx, part, reference);
        g_impl->AstNodeSetParent(g_ctx, reference, newExpr);
        g_impl->AstNodeSetParent(g_ctx, string, newExpr);
        g_impl->AstNodeSetParent(g_ctx, newExpr, trowState);
        return trowState;
    }
    return ast;
}

/*
 *  Test the content of the ThrowStatement scene property
 */
static bool StatsThrowStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    const es2panda_AstNode *argument = g_impl->ThrowStatementArgumentConst(context, throwStatement);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(argument)));
    if (str.find("new Error") == std::string::npos) {
        std::cout << "Fail to find argument value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the UpdateThrowStatement scene contents
 */
es2panda_AstNode *UpdateThrowStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsThrowStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Error"));
        es2panda_AstNode *string = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("test"));
        es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart1(g_ctx, ident);
        es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, part);
        es2panda_AstNode *newExpr = g_impl->CreateETSNewClassInstanceExpression(g_ctx, reference, &string, 1);
        es2panda_AstNode *trowState = g_impl->UpdateThrowStatement(g_ctx, ast, newExpr);
        g_impl->AstNodeSetParent(g_ctx, ident, part);
        g_impl->AstNodeSetParent(g_ctx, part, reference);
        g_impl->AstNodeSetParent(g_ctx, reference, newExpr);
        g_impl->AstNodeSetParent(g_ctx, string, newExpr);
        g_impl->AstNodeSetParent(g_ctx, newExpr, trowState);
        return trowState;
    }
    return ast;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateExpressionStatementHandle,
                                                const_cast<char *>("CreateExpressionStatementHandle"));
    g_impl->AstNodeIterateConst(context, ast, FindExpressionStatementLet);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("(a--)") == std::string::npos) {
        std::cout << "Fail to find create expression statement value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateExpressionStatementHandle,
                                                const_cast<char *>("UpdateExpressionStatementHandle"));
    g_impl->AstNodeIterateConst(context, ast, FindExpressionStatementLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("(a++)") == std::string::npos) {
        std::cout << "Fail to find update expression statement value." << std::endl;
        return false;
    }
    if (!StatsExpressionStatementHandle(context, ast)) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateThrowStatementHandle,
                                                const_cast<char *>("CreateThrowStatementHandle"));
    g_impl->AstNodeIterateConst(context, ast, FindThrowStatementLet);
    std::string throwCreateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (throwCreateStr.find("throw new Error") == std::string::npos) {
        std::cout << "Fail to find create throw statement value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateThrowStatementHandle,
                                                const_cast<char *>("UpdateThrowStatementHandle"));
    g_impl->AstNodeIterateConst(context, ast, FindThrowStatementLet);
    std::string throwUpdateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (throwUpdateStr.find("throw new Error") == std::string::npos) {
        std::cout << "Fail to find update throw statement value." << std::endl;
        return false;
    }
    if (!StatsThrowStatementHandle(context, ast)) {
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