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
 * AstNodeIterateConst
 * ContextProgram
 * CreateConfig
 * CreateContextFromString
 * CreateValidationInfo
 * CreateValidationInfo1
 * DestroyConfig
 * IdentifierValidateExpression
 * IsIdentifier
 * ProgramPackageStartConst
 * ValidationInfoFailConst
 */

static std::string source = R"(
let num: number = 1;
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_idNode = nullptr;

static void FindIdentifier(es2panda_AstNode *ast)
{
    if (!g_impl->IsIdentifier(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindIdentifier);
        return;
    }
    g_idNode = ast;
}

static bool Check(es2panda_Context *context)
{
    es2panda_ValidationInfo *info = g_impl->IdentifierValidateExpression(context, g_idNode);
    if (info == nullptr) {
        std::cerr << "validation info is null" << std::endl;
        return false;
    }
    if (!g_impl->ValidationInfoFailConst(context, info)) {
        std::cerr << "validation info is fail" << std::endl;
        return false;
    }
    es2panda_ValidationInfo *newInfo = g_impl->CreateValidationInfo(context);
    if (newInfo == nullptr) {
        std::cerr << "create validation info failed" << std::endl;
        return false;
    }
    if (g_impl->ValidationInfoFailConst(context, newInfo)) {
        std::cerr << "new validation info is fail" << std::endl;
        return false;
    }

    const es2panda_SourcePosition *program = g_impl->ProgramPackageStartConst(context, g_impl->ContextProgram(context));
    char msg[] = "test";
    newInfo = g_impl->CreateValidationInfo1(context, msg, const_cast<es2panda_SourcePosition *>(program));
    if (newInfo == nullptr) {
        std::cerr << "create validation info failed 2" << std::endl;
        return false;
    }

    return true;
}

static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindIdentifier);
    if (g_idNode == nullptr) {
        std::cerr << "Fail to find identifier." << std::endl;
        return false;
    }

    if (!Check(context)) {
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
        std::cerr << "Fail to execute on AfterParse phase" << std::endl;
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
