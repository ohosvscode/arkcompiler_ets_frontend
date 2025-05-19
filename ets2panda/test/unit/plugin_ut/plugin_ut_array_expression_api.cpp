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
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or g_implied.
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
 *   ArrayExpressionDecoratorsConst
 *   ArrayExpressionElements
 *   ArrayExpressionElementsConst
 *   ArrayExpressionIsDeclarationConst
 *   ArrayExpressionIsOptionalConst
 *   ArrayExpressionSetDeclaration
 *   ArrayExpressionSetElements
 *   ArrayExpressionSetOptional
 *   ArrayExpressionTypeAnnotationConst
 *   ArrayExpressionValidateExpression
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateArrayExpression
 *   CreateArrayExpression1
 *   CreateConfig
 *   CreateContextFromString
 *   CreateNumberLiteral
 *   DestroyConfig
 *   IsArrayExpression
 *   UpdateArrayExpression
 *   UpdateArrayExpression1
 */

static std::string source = R"(
    let arr = [1, 2];
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *arrExpr = nullptr;
static es2panda_Context *g_ctx = nullptr;

static void FindArrayExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsArrayExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindArrayExpression);
        return;
    }
    arrExpr = ast;
}

/*
 *    Test SetAndGetArrayExpressionValue API.
 */
static bool SetAndGetArrayExpressionValue(es2panda_Context *context)
{
    es2panda_AstNode *arg4 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(context, 8));
    es2panda_AstNode *arg5 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(context, 9));
    es2panda_AstNode *arguments1[] = {arg4, arg5};
    int32_t argumentsLen = 2;
    g_impl->ArrayExpressionSetElements(context, arrExpr, arguments1, argumentsLen);
    g_impl->ArrayExpressionSetDeclaration(context, arrExpr);
    g_impl->ArrayExpressionSetOptional(context, arrExpr, true);
    g_impl->ArrayExpressionValidateExpression(context, arrExpr);
    size_t elementsLen = 0;
    es2panda_AstNode **elements = g_impl->ArrayExpressionElements(context, arrExpr, &elementsLen);
    es2panda_AstNode **elementsConst = g_impl->ArrayExpressionElementsConst(context, arrExpr, &elementsLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, elements[0]), "8") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, elementsConst[1]), "9") == 0)) {
        return false;
    }

    size_t decoratorsLen = 0;
    es2panda_AstNode **decorators = g_impl->ArrayExpressionDecoratorsConst(context, arrExpr, &decoratorsLen);
    if (!decorators) {
        std::cout << "The decorators is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *typeAnnotationVal = g_impl->ArrayExpressionTypeAnnotationConst(context, arrExpr);
    if (typeAnnotationVal != nullptr) {
        std::cout << "The typeAnnotation is nullptr." << std::endl;
        return false;
    }

    if (!g_impl->ArrayExpressionIsDeclarationConst(context, arrExpr)) {
        std::cout << "The array expression is not declaration." << std::endl;
        return false;
    }

    if (!g_impl->ArrayExpressionIsOptionalConst(context, arrExpr)) {
        std::cout << "The array expression is not optional." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test CreateArrayExpression API.
 *  "let arr = [1, 2];"
 *  is changed to
 *  "let arr = [3, 4];"
 */
es2panda_AstNode *TransformCreateArrayExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsArrayExpression(ast)) {
        es2panda_AstNode *arg1 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 3));
        es2panda_AstNode *arg2 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 4));
        es2panda_AstNode *arguments[] = {arg1, arg2};
        size_t argumentsLen = sizeof(arguments) / sizeof(arguments[0]);
        es2panda_AstNode *arrayExpression = g_impl->CreateArrayExpression(g_ctx, arguments, argumentsLen);
        g_impl->AstNodeSetParent(g_ctx, arg1, arrayExpression);
        g_impl->AstNodeSetParent(g_ctx, arg2, arrayExpression);
        return arrayExpression;
    }
    return ast;
}

/*
 *  Test CreateArrayExpression1 API.
 *  "let arr = [1, 2];"
 *  is changed to
 *  "let arr = [7, 8];"
 */
es2panda_AstNode *TransformCreateArrayExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsArrayExpression(ast)) {
        es2panda_AstNode *arg1 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 7));
        es2panda_AstNode *arg2 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 8));
        es2panda_AstNode *arguments[] = {arg1, arg2};
        size_t argumentsLen = sizeof(arguments) / sizeof(arguments[0]);
        es2panda_AstNode *arrayExpression =
            g_impl->CreateArrayExpression1(g_ctx, AST_NODE_TYPE_ARRAY_EXPRESSION, arguments, argumentsLen, false);
        g_impl->AstNodeSetParent(g_ctx, arg1, arrayExpression);
        g_impl->AstNodeSetParent(g_ctx, arg2, arrayExpression);
        return arrayExpression;
    }
    return ast;
}

/*
 *  Test UpdateArrayExpression API.
 *  "let arr = [1, 2];"
 *  is changed to
 *  "let arr = [5, 6];"
 */
es2panda_AstNode *TransformUpdateArrayExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsArrayExpression(ast)) {
        es2panda_AstNode *arg1 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 5));
        es2panda_AstNode *arg2 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 6));
        es2panda_AstNode *arguments[] = {arg1, arg2};
        size_t argumentsLen = sizeof(arguments) / sizeof(arguments[0]);
        es2panda_AstNode *arrayExpression = g_impl->UpdateArrayExpression(g_ctx, ast, arguments, argumentsLen);
        g_impl->AstNodeSetParent(g_ctx, arg1, arrayExpression);
        g_impl->AstNodeSetParent(g_ctx, arg2, arrayExpression);
        return arrayExpression;
    }
    return ast;
}

/*
 *  Test UpdateArrayExpression1 API.
 *  "let arr = [1, 2];"
 *  is changed to
 *  "let arr = [9, 10];"
 */
es2panda_AstNode *TransformUpdateArrayExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsArrayExpression(ast)) {
        es2panda_AstNode *arg1 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 9));
        es2panda_AstNode *arg2 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 10));
        es2panda_AstNode *arguments[] = {arg1, arg2};
        size_t argumentsLen = sizeof(arguments) / sizeof(arguments[0]);
        es2panda_AstNode *arrayExpression =
            g_impl->UpdateArrayExpression1(g_ctx, ast, AST_NODE_TYPE_ARRAY_EXPRESSION, arguments, argumentsLen, false);
        g_impl->AstNodeSetParent(g_ctx, arg1, arrayExpression);
        g_impl->AstNodeSetParent(g_ctx, arg2, arrayExpression);
        return arrayExpression;
    }
    return ast;
}

/*
 *    Test ArrayExpression API.
 */
static bool ArrayExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindArrayExpression);
    if (arrExpr == nullptr) {
        std::cout << "Fail to find array expression." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateArrayExpression,
                                                const_cast<char *>("TransformCreateArrayExpression"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("[3, 4]") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateArrayExpression,
                                                const_cast<char *>("TransformUpdateArrayExpression"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("[5, 6]") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateArrayExpression1,
                                                const_cast<char *>("TransformCreateArrayExpression1"));
    std::string create1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1.find("[7, 8]") == std::string::npos) {
        std::cout << "Fail to find create1 expression value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateArrayExpression1,
                                                const_cast<char *>("TransformUpdateArrayExpression1"));
    std::string update1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update1.find("[9, 10]") == std::string::npos) {
        std::cout << "Fail to find update1 expression value." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindArrayExpression);
    if (!SetAndGetArrayExpressionValue(context)) {
        std::cout << "Fail to set and get array expression value." << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ArrayExpressionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}

// NOLINTEND
