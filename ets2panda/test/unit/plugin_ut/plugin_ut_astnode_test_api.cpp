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
 *   AstNodeIterateConst
 *   CreateConfig
 *   CreateContextFromString
 *   DestroyConfig
 *   IsDummyNode
 *   IsETSTypeReferencePart
 *   IsRestElement
 *   IsTSThisType
 */

static std::string source = R"(
class A {
    foo(): this {
        return this;
    }
}

new number[5];

class Foo<T> {
    constructor(...o: T[]) {}
    static of<T>(...vl: int[]) : Foo<T> {
        const r = new Foo<T>()
        return r
    }
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *thisType = nullptr;
static es2panda_AstNode *typeRefPart = nullptr;
static es2panda_AstNode *restElement = nullptr;

static void FindTSThisType(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSThisType(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSThisType);
        return;
    }
    thisType = ast;
}

static void FindETSTypeReferencePart(es2panda_AstNode *ast)
{
    if (!g_impl->IsETSTypeReferencePart(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindETSTypeReferencePart);
        return;
    }
    typeRefPart = ast;
}

static void FindRestElement(es2panda_AstNode *ast)
{
    if (!g_impl->IsRestElement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindRestElement);
        return;
    }
    restElement = ast;
}

static bool TSThisTypeHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSThisType);
    g_impl->AstNodeIterateConst(context, ast, FindETSTypeReferencePart);
    g_impl->AstNodeIterateConst(context, ast, FindRestElement);
    if (thisType == nullptr) {
        std::cerr << "Fail to find TSThisType." << std::endl;
        return false;
    }
    if (typeRefPart == nullptr) {
        std::cerr << "Fail to find ETSTypeReferencePart." << std::endl;
        return false;
    }
    if (restElement == nullptr) {
        std::cerr << "Fail to find RestElement." << std::endl;
        return false;
    }
    if (g_impl->IsDummyNode(thisType)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, TSThisTypeHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
