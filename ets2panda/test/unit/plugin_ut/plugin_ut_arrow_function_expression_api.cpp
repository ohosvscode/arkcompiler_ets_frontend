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
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or g_g_implied.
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
 *   ArrowFunctionExpressionAnnotationsConst
 *   ArrowFunctionExpressionFunction
 *   ArrowFunctionExpressionFunctionConst
 *   ArrowFunctionExpressionSetAnnotations
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateArrowFunctionExpression
 *   CreateArrowFunctionExpression1
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart1
 *   CreateIdentifier1
 *   DestroyConfig
 *   IsArrowFunctionExpression
 *   UpdateArrowFunctionExpression
 *   UpdateArrowFunctionExpression1
 */

static std::string source = R"(
const foo = (b: number) => {
    return b;
};
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *arrowFuncExpr = nullptr;
static es2panda_Context *g_ctx = nullptr;

es2panda_AstNode *parNode;
es2panda_Context *newCtx;

static void FindArrowFunctionExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsArrowFunctionExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindArrowFunctionExpression);
        return;
    }
    arrowFuncExpr = ast;
}

es2panda_AstNode *TraverseCreate(es2panda_AstNode *ast)
{
    if (g_impl->IsArrowFunctionExpression(ast)) {
        es2panda_AstNode *func = g_impl->ArrowFunctionExpressionFunction(g_ctx, arrowFuncExpr);
        es2panda_AstNode *arrowFunctionExpr = g_impl->CreateArrowFunctionExpression(g_ctx, func);
        es2panda_AstNode *arg1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, arg1);
        es2panda_AstNode *typeReference1 = g_impl->CreateETSTypeReference(g_ctx, part1);
        es2panda_AstNode *annotations[] = {typeReference1};
        size_t annotationsLen = 1;
        g_impl->ArrowFunctionExpressionSetAnnotations(g_ctx, arrowFuncExpr, annotations, annotationsLen);
        g_impl->AstNodeSetParent(g_ctx, func, arrowFunctionExpr);
        g_impl->AstNodeSetParent(g_ctx, arg1, arrowFunctionExpr);
        g_impl->AstNodeSetParent(g_ctx, part1, typeReference1);
        g_impl->AstNodeSetParent(g_ctx, typeReference1, arrowFunctionExpr);
        return arrowFunctionExpr;
    }
    return ast;
}

es2panda_AstNode *TraverseUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsArrowFunctionExpression(ast)) {
        es2panda_AstNode *func = g_impl->ArrowFunctionExpressionFunction(g_ctx, arrowFuncExpr);
        es2panda_AstNode *arrowFunctionExpr = g_impl->UpdateArrowFunctionExpression(g_ctx, arrowFuncExpr, func);
        g_impl->AstNodeSetParent(g_ctx, func, arrowFunctionExpr);
        return arrowFunctionExpr;
    }
    return ast;
}

es2panda_AstNode *TraverseCreate1(es2panda_AstNode *ast)
{
    if (g_impl->IsArrowFunctionExpression(ast)) {
        es2panda_AstNode *arrowFunctionExpr = g_impl->CreateArrowFunctionExpression1(g_ctx, arrowFuncExpr);
        return arrowFunctionExpr;
    }
    return ast;
}

es2panda_AstNode *TraverseUpdate1(es2panda_AstNode *ast)
{
    if (g_impl->IsArrowFunctionExpression(ast)) {
        es2panda_AstNode *arrowFunctionExpr =
            g_impl->UpdateArrowFunctionExpression1(g_ctx, arrowFuncExpr, arrowFuncExpr);
        return arrowFunctionExpr;
    }
    return ast;
}

static bool GetArrowFunctionExpressionValue(es2panda_Context *context)
{
    es2panda_AstNode *func = g_impl->ArrowFunctionExpressionFunction(g_ctx, arrowFuncExpr);
    g_impl->ArrowFunctionExpressionFunctionConst(g_ctx, arrowFuncExpr);
    std::string funcStr(g_impl->AstNodeDumpEtsSrcConst(context, func));
    if (funcStr.find("b: number") == std::string::npos) {
        return false;
    }
    size_t returnTypeLen = 0;
    es2panda_AstNode **annotationConst =
        g_impl->ArrowFunctionExpressionAnnotationsConst(context, arrowFuncExpr, &returnTypeLen);
    es2panda_AstNode **annotation =
        g_impl->ArrowFunctionExpressionAnnotationsConst(context, arrowFuncExpr, &returnTypeLen);
    if (!annotation || !annotationConst) {
        std::cerr << "Fail to get annotations of arrow function expression." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the arrow function expression api.
 */
static bool ArrowFunctionExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindArrowFunctionExpression);
    if (arrowFuncExpr == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseCreate, const_cast<char *>("TraverseCreate"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("(b: number) =>") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindArrowFunctionExpression);
    if (!GetArrowFunctionExpressionValue(context)) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindArrowFunctionExpression);
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseUpdate, const_cast<char *>("TraverseUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("(b: number) =>") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindArrowFunctionExpression);
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseCreate1, const_cast<char *>("TraverseCreate1"));
    std::string create1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1.find("(b: number) =>") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindArrowFunctionExpression);
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseUpdate1, const_cast<char *>("TraverseUpdate1"));
    std::string update11(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update11.find("(b: number) =>") == std::string::npos) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ArrowFunctionExpressionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
