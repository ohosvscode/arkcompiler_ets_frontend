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
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeTransformChildrenRecursively
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSPrimitiveType
 *   DestroyConfig
 *   ETSPrimitiveTypeGetPrimitiveTypeConst
 *   IsETSPrimitiveType
 *   UpdateETSPrimitiveType
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *primitiveType = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
let fp: (() => void)|null = (): void => {};
)");

static void FindETSPrimitiveType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSPrimitiveType(ast)) {
        primitiveType = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSPrimitiveType);
}

/*
 *    Test CreateETSPrimitiveType
 *     "let fp: (() => void)|null = (): void => {}"
 *    is changed to
 *    "let fp: (() => char)|null = (): char => {}"
 */
es2panda_AstNode *TransformCreateETSPrimitiveType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSPrimitiveType(ast)) {
        es2panda_AstNode *returnType = g_impl->CreateETSPrimitiveType(g_ctx, PRIMITIVE_TYPE_CHAR);
        return returnType;
    }
    return ast;
}

/*
 *    Test UpdateETSPrimitiveType
 *     "let fp: (() => void)|null = (): void => {}"
 *    is changed to
 *    "let fp: (() => int)|null = (): int => {}"
 */
es2panda_AstNode *TransformUpdateETSPrimitiveType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSPrimitiveType(ast)) {
        es2panda_AstNode *returnType = g_impl->UpdateETSPrimitiveType(g_ctx, ast, PRIMITIVE_TYPE_INT);
        return returnType;
    }
    return ast;
}

static bool ETSPrimitiveTypeHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSPrimitiveType);
    if (primitiveType == nullptr) {
        std::cerr << "not found functionType" << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateETSPrimitiveType,
                                                const_cast<char *>("TransformCreateETSPrimitiveType"));
    g_impl->AstNodeIterateConst(context, ast, FindETSPrimitiveType);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("char") == std::string::npos) {
        return false;
    }

    Es2pandaPrimitiveType type = g_impl->ETSPrimitiveTypeGetPrimitiveTypeConst(g_ctx, primitiveType);
    if (type != PRIMITIVE_TYPE_CHAR) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateETSPrimitiveType,
                                                const_cast<char *>("TransformUpdateETSPrimitiveType"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("int") == std::string::npos) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ETSPrimitiveTypeHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND