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
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSNewMultiDimArrayInstanceExpression
 *   CreateETSNewMultiDimArrayInstanceExpression1
 *   CreateNumberLiteral
 *   DestroyConfig
 *   ETSNewMultiDimArrayInstanceExpressionDimensions
 *   ETSNewMultiDimArrayInstanceExpressionDimensionsConst
 *   ETSNewMultiDimArrayInstanceExpressionSetSignature
 *   ETSNewMultiDimArrayInstanceExpressionSignature
 *   ETSNewMultiDimArrayInstanceExpressionSignatureConst
 *   ETSNewMultiDimArrayInstanceExpressionTypeReference
 *   ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst
 *   IsETSNewMultiDimArrayInstanceExpression
 *   UpdateETSNewMultiDimArrayInstanceExpression
 *   UpdateETSNewMultiDimArrayInstanceExpression1
 *
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *newmulti = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
function bar() : void {
    let b: byte[][] = new byte[4][4];
}
)");

static void FindETSNewMultiDimArrayInstanceExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewMultiDimArrayInstanceExpression(ast)) {
        newmulti = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSNewMultiDimArrayInstanceExpression);
}

/*
 *    Test case for CreateETSNewMultiDimArrayInstanceExpression
 *    "new byte[4][4]"
 *    is changed to
 *    "new byte[5][5]"
 */
es2panda_AstNode *TransformCreateETSNewMultiDimArrayInstanceExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewMultiDimArrayInstanceExpression(ast)) {
        es2panda_AstNode *typeRef = g_impl->ETSNewMultiDimArrayInstanceExpressionTypeReference(g_ctx, ast);
        es2panda_AstNode *dim5 = g_impl->CreateNumberLiteral(g_ctx, 5);
        es2panda_AstNode *dim5_2 = g_impl->CreateNumberLiteral(g_ctx, 5);
        es2panda_AstNode *newDims[] = {dim5, dim5_2};
        size_t newDimssLen = sizeof(newDims) / sizeof(newDims[0]);

        es2panda_AstNode *newArray =
            g_impl->CreateETSNewMultiDimArrayInstanceExpression(g_ctx, typeRef, newDims, newDimssLen);

        g_impl->AstNodeSetParent(g_ctx, dim5, newArray);
        g_impl->AstNodeSetParent(g_ctx, dim5_2, newArray);

        es2panda_Signature *sig = g_impl->ETSNewMultiDimArrayInstanceExpressionSignature(g_ctx, ast);
        if (sig) {
            g_impl->ETSNewMultiDimArrayInstanceExpressionSetSignature(g_ctx, newArray, sig);
        }

        return newArray;
    }
    return ast;
}

/*
 *    Test case for CreateETSNewMultiDimArrayInstanceExpression1
 *    "new byte[4][4]"
 *    is changed to
 *    "new byte[6][6]"
 */
es2panda_AstNode *TransformCreateETSNewMultiDimArrayInstanceExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewMultiDimArrayInstanceExpression(ast)) {
        es2panda_AstNode *typeRef = g_impl->ETSNewMultiDimArrayInstanceExpressionTypeReference(g_ctx, ast);

        es2panda_AstNode *dim5 = g_impl->CreateNumberLiteral(g_ctx, 6);
        es2panda_AstNode *dim5_2 = g_impl->CreateNumberLiteral(g_ctx, 6);
        es2panda_AstNode *newDims[] = {dim5, dim5_2};
        size_t newDimssLen = sizeof(newDims) / sizeof(newDims[0]);
        es2panda_AstNode *newArray =
            g_impl->CreateETSNewMultiDimArrayInstanceExpression(g_ctx, typeRef, newDims, newDimssLen);
        g_impl->AstNodeSetParent(g_ctx, dim5, newArray);
        g_impl->AstNodeSetParent(g_ctx, dim5_2, newArray);

        es2panda_AstNode *newArray1 = g_impl->CreateETSNewMultiDimArrayInstanceExpression1(g_ctx, newArray);
        g_impl->AstNodeSetParent(g_ctx, dim5, newArray1);
        g_impl->AstNodeSetParent(g_ctx, dim5_2, newArray1);
        g_impl->AstNodeSetParent(g_ctx, newArray, newArray1);

        es2panda_Signature *sig = g_impl->ETSNewMultiDimArrayInstanceExpressionSignature(g_ctx, ast);
        if (sig) {
            g_impl->ETSNewMultiDimArrayInstanceExpressionSetSignature(g_ctx, newArray1, sig);
        }
        return newArray1;
    }
    return ast;
}

/*
 *    Test case for UpdateETSNewMultiDimArrayInstanceExpression
 *    "new byte[4][4]"
 *    is changed to
 *    "new byte[7][7]"
 */
es2panda_AstNode *TransformUpdateETSNewMultiDimArrayInstanceExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewMultiDimArrayInstanceExpression(ast)) {
        es2panda_AstNode *newDims[2] = {g_impl->CreateNumberLiteral(g_ctx, 7), g_impl->CreateNumberLiteral(g_ctx, 7)};

        es2panda_AstNode *typeRef = g_impl->ETSNewMultiDimArrayInstanceExpressionTypeReference(g_ctx, ast);

        size_t dimensionsLen = 2;
        es2panda_AstNode *newNode =
            g_impl->UpdateETSNewMultiDimArrayInstanceExpression(g_ctx, ast, typeRef, newDims, dimensionsLen);

        for (int i = 0; i < 2; i++) {
            g_impl->AstNodeSetParent(g_ctx, newDims[i], newNode);
        }

        return newNode;
    }
    return ast;
}

/*
 *    Test case for UpdateETSNewMultiDimArrayInstanceExpression1
 *    "new byte[4][4]"
 *    is changed to
 *    "new byte[2][2]"
 */
es2panda_AstNode *TransformUpdateETSNewMultiDimArrayInstanceExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewMultiDimArrayInstanceExpression(ast)) {
        es2panda_AstNode *newDims[] = {g_impl->CreateNumberLiteral(g_ctx, 2), g_impl->CreateNumberLiteral(g_ctx, 2)};
        size_t dimsLen = 2;

        es2panda_AstNode *other = g_impl->CreateETSNewMultiDimArrayInstanceExpression(
            g_ctx, g_impl->ETSNewMultiDimArrayInstanceExpressionTypeReference(g_ctx, ast), newDims, dimsLen);
        es2panda_AstNode **dimensions = g_impl->ETSNewMultiDimArrayInstanceExpressionDimensions(g_ctx, ast, &dimsLen);
        if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(g_ctx, dimensions[0]), "7") == 0)) {
            return nullptr;
        }
        es2panda_AstNode **dimensions1 =
            g_impl->ETSNewMultiDimArrayInstanceExpressionDimensionsConst(g_ctx, ast, &dimsLen);
        if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(g_ctx, dimensions1[0]), "7") == 0)) {
            return nullptr;
        }

        es2panda_AstNode *updated = g_impl->UpdateETSNewMultiDimArrayInstanceExpression1(g_ctx, ast, other);

        for (size_t i = 0; i < dimsLen; ++i) {
            g_impl->AstNodeSetParent(g_ctx, newDims[i], updated);
        }

        if (auto sig = g_impl->ETSNewMultiDimArrayInstanceExpressionSignature(g_ctx, ast)) {
            g_impl->ETSNewMultiDimArrayInstanceExpressionSetSignature(g_ctx, updated, sig);
        }

        return updated;
    }
    return ast;
}

/*
 *    Test ETSNewMultiDimArrayInstanceExpression Api
 */
static bool TestNewMultiDimArrayInstanceExpression(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *typeReference = g_impl->ETSNewMultiDimArrayInstanceExpressionTypeReference(context, ast);
    const es2panda_AstNode *typeReferenceConst =
        g_impl->ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst(context, ast);
    if (typeReference == nullptr || typeReferenceConst == nullptr || typeReference != typeReferenceConst) {
        return false;
    }

    es2panda_Signature *signature = g_impl->ETSNewMultiDimArrayInstanceExpressionSignature(context, ast);
    if (signature == nullptr) {
        return false;
    }

    const es2panda_Signature *signatureConst =
        g_impl->ETSNewMultiDimArrayInstanceExpressionSignatureConst(context, ast);
    if (signatureConst == nullptr || signature != signatureConst) {
        return false;
    }

    g_impl->ETSNewMultiDimArrayInstanceExpressionSetSignature(context, ast, signature);

    return true;
}

/*
 *    Test case for ETSNewMultiDimArrayInstanceExpression
 */
static bool ETSNewMultiDimArrayInstanceExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSNewMultiDimArrayInstanceExpression);
    if (newmulti == nullptr) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateETSNewMultiDimArrayInstanceExpression,
                                                const_cast<char *>("TransformCreateETSNewMultiDimAInstanceExpression"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("new byte[5][5]") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(
        g_ctx, ast, TransformCreateETSNewMultiDimArrayInstanceExpression1,
        const_cast<char *>("TransformCreateETSNewMultiDimAInstanceExpression1"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("new byte[6][6]") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(
        g_ctx, ast, TransformUpdateETSNewMultiDimArrayInstanceExpression,
        const_cast<char *>("TransformUpdateETSNewMultiDimArrayInstanceExpression"));
    std::string str2(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str2.find("new byte[7][7]") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(
        g_ctx, ast, TransformUpdateETSNewMultiDimArrayInstanceExpression1,
        const_cast<char *>("TransformUpdateETSNewMultiDimArrayInstanceExpression1"));
    std::string str3(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str3.find("new byte[2][2]") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindETSNewMultiDimArrayInstanceExpression);
    if (!TestNewMultiDimArrayInstanceExpression(context, ast)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ETSNewMultiDimArrayInstanceExpressionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND