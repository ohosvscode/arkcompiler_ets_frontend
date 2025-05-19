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
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN
/*
 * Covered C API List:
 *   AstNodeDumpJSONConst
 *   AstNodeIterateConst
 *   CreateConfig
 *   CreateContextFromString
 *   DestroyConfig
 *   IsMemberExpression
 *   MemberExpressionPropVar
 *   VariableNameConst
 */

static std::string source = R"(
    class A {
        name: string = "xtyi";
        age: int = 18;
        address: string = "china";
    }
    let a = new A();
    a.name;
)";
static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_memberExpression = nullptr;

static void FindMemberExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsMemberExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMemberExpression);
        return;
    }
    g_memberExpression = ast;
}

static bool Check(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindMemberExpression);
    if (!g_memberExpression) {
        std::cerr << "Fail to find let statement." << std::endl;
        return false;
    }

    es2panda_Variable *prop = g_impl->MemberExpressionPropVar(context, g_memberExpression);
    if (!prop) {
        std::cerr << "Fail to find property." << std::endl;
        return false;
    }
    auto name = g_impl->VariableNameConst(context, prop);
    if (strcmp(name, "name") != 0) {
        std::cerr << "Fail to find property name." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Various testing entrances
 */
static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!Check(context, ast)) {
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
    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_CHECKED, Handle);
    if (retCode != 0) {
        std::cerr << "Fail to execute on AfterCheck phase" << std::endl;
        g_impl->DestroyConfig(config);
        return retCode;
    }
    g_ctx = g_impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_LOWERED, Handle);
    if (retCode != 0) {
        std::cerr << "Fail to execute on AfterLowerings phase" << std::endl;
        g_impl->DestroyConfig(config);
        return retCode;
    }
    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
