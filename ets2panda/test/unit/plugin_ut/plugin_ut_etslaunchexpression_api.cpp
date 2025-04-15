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
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateCallExpression
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSLaunchExpression
 *   CreateIdentifier1
 *   DestroyConfig
 *   ETSLaunchExpressionCallConst
 *   IsETSLaunchExpression
 *   UpdateETSLaunchExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *metaProperty = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
function fooInt(): int {
    return 5;
}

function bar(): int {
    return 10;
}

function xun(): int {
    return 15;
}

function main(): void {
    let p: Promise<int> = launch fooInt();
}
)");

static void FindMetaProperty(es2panda_AstNode *ast)
{
    if (g_impl->IsETSLaunchExpression(ast)) {
        metaProperty = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindMetaProperty);
}

/*
 *    Test CreateMetaProperty Api
 *    "let p: Promise<int> = launch fooInt();"
 *    is changed to
 *    "let p: Promise<int> = launch bar();"
 */
es2panda_AstNode *TransformCreateMetaProperty(es2panda_AstNode *ast)
{
    if (g_impl->IsETSLaunchExpression(ast)) {
        es2panda_AstNode *newFunc = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("bar"));
        es2panda_AstNode *newCallExpr = g_impl->CreateCallExpression(g_ctx, newFunc, nullptr, 0, nullptr, false, false);
        es2panda_AstNode *newLaunch = g_impl->CreateETSLaunchExpression(g_ctx, newCallExpr);
        g_impl->AstNodeSetParent(g_ctx, newFunc, newCallExpr);
        g_impl->AstNodeSetParent(g_ctx, newCallExpr, newLaunch);
        return newLaunch;
    }
    return ast;
}

/*
 *    Test pdateMetaProperty Api
 *    "let p: Promise<int> = launch fooInt();"
 *    is changed to
 *    "let p: Promise<int> = launch xun();"
 */
es2panda_AstNode *TransformUpdateMetaProperty(es2panda_AstNode *ast)
{
    if (g_impl->IsETSLaunchExpression(ast)) {
        es2panda_AstNode *newFunc = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("xun"));
        es2panda_AstNode *newCallExpr = g_impl->CreateCallExpression(g_ctx, newFunc, nullptr, 0, nullptr, false, false);
        es2panda_AstNode *newLaunch = g_impl->UpdateETSLaunchExpression(g_ctx, ast, newCallExpr);
        g_impl->AstNodeSetParent(g_ctx, newFunc, newCallExpr);
        g_impl->AstNodeSetParent(g_ctx, newCallExpr, newLaunch);
        return newLaunch;
    }
    return ast;
}

static bool ClassPropertyHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindMetaProperty);
    if (metaProperty == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateMetaProperty,
                                                const_cast<char *>("TransformCreateMetaProperty"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("bar") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateMetaProperty,
                                                const_cast<char *>("TransformUpdateMetaProperty"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("xun") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindMetaProperty);
    const es2panda_AstNode *callConst = g_impl->ETSLaunchExpressionCallConst(g_ctx, metaProperty);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(callConst)), "xun()") == 0)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ClassPropertyHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND