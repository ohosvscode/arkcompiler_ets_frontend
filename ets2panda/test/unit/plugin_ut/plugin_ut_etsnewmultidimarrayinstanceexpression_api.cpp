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
 *   CreateConfig
 *   CreateContextFromString
 *   DestroyConfig
 *   ETSNewMultiDimArrayInstanceExpressionSetSignature
 *   ETSNewMultiDimArrayInstanceExpressionSignature
 *   ETSNewMultiDimArrayInstanceExpressionSignatureConst
 *   ETSNewMultiDimArrayInstanceExpressionTypeReference
 *   ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst
 *   IsETSNewMultiDimArrayInstanceExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *newmulti = nullptr;
static es2panda_AstNode *parameter = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
function bar() : void {
    let b: byte[][] = new byte[4][4];
}
type YI<Item, T extends Array<Item>> = Item
)");

static void FindETSNewMultiDimArrayInstanceExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewMultiDimArrayInstanceExpression(ast)) {
        newmulti = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSNewMultiDimArrayInstanceExpression);
}

static void FindTSTypeParameter(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeParameter(ast)) {
        parameter = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeParameter);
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
    g_impl->AstNodeIterateConst(context, ast, FindTSTypeParameter);
    if (newmulti == nullptr || parameter == nullptr) {
        std::cerr << "Fail to find ETSNewMultiDimArrayInstanceExpression or TSTypeParameter." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindETSNewMultiDimArrayInstanceExpression);
    if (!TestNewMultiDimArrayInstanceExpression(context, ast)) {
        std::cerr << "TestNewMultiDimArrayInstanceExpression failed." << std::endl;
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