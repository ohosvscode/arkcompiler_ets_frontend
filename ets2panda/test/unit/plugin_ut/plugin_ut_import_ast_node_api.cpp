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
 *   AstNodeEndConst
 *   AstNodeIterateConst
 *   AstNodeIterateRecursivelyConst
 *   AstNodeIterateRecursivelyPostorderConst
 *   AstNodeIterateRecursivelyPreorderConst
 *   AstNodeRangeConst
 *   AstNodeSetEnd
 *   AstNodeSetStart
 *   AstNodeStartConst
 *   ContextState
 *   CreateConfig
 *   CreateContextFromString
 *   CreateSourcePosition
 *   CreateStringLiteral1
 *   DestroyConfig
 *   ETSParserGetImportPathManager
 *   ImportPathManagerMarkAsParsed
 *   ImportPathManagerResolvePathAPIConst
 *   IsScriptFunction
 *   ProceedToState
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *scriptFunc = nullptr;

static std::string g_source = R"(
class User {
    data: int = 2;
}
const obj: User = { data: 0 }

function main() { let a = 5;}

)";

static void FindScriptFunction(es2panda_AstNode *ast)
{
    if (g_impl->IsScriptFunction(ast)) {
        scriptFunc = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindScriptFunction);
}

/*
 *  Test the content of the StatsAstNode scene property
 */
static bool StatsAstNode(es2panda_Context *context, int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return INVALID_ARGC_ERROR_CODE;
    }
    g_impl->ImportPathManagerMarkAsParsed(context, g_impl->ETSParserGetImportPathManager(context),
                                          const_cast<char *>("./export.ets"));
    auto import_path_literal = g_impl->CreateStringLiteral1(context, const_cast<char *>("./export.ets"));
    g_impl->AstNodeSetStart(context, import_path_literal, g_impl->CreateSourcePosition(context, 0, 0));
    g_impl->AstNodeSetEnd(context, import_path_literal, g_impl->CreateSourcePosition(context, 0, 0));
    auto resolved_path = g_impl->ImportPathManagerResolvePathAPIConst(
        context, g_impl->ETSParserGetImportPathManager(context), argv[argc - 1], import_path_literal);
    if (strstr(resolved_path, "export.ets") == nullptr) {
        return false;
    }

    const es2panda_SourcePosition *start = g_impl->AstNodeStartConst(context, import_path_literal);
    if (start == nullptr) {
        return false;
    }

    const es2panda_SourcePosition *end = g_impl->AstNodeEndConst(context, import_path_literal);
    if (end == nullptr) {
        return false;
    }

    const es2panda_SourceRange *range = g_impl->AstNodeRangeConst(context, import_path_literal);
    if (range == nullptr) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateRecursivelyConst(context, ast, FindScriptFunction);
    g_impl->AstNodeIterateRecursivelyPreorderConst(context, ast, FindScriptFunction);
    g_impl->AstNodeIterateRecursivelyPostorderConst(context, ast, FindScriptFunction);
    if (scriptFunc == nullptr) {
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

    g_ctx = g_impl->CreateContextFromString(config, g_source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    g_impl->ProceedToState(g_ctx, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", g_ctx);

    if (!StatsAstNode(g_ctx, argc, argv)) {
        return TEST_ERROR_CODE;
    }

    g_impl->ProceedToState(g_ctx, ES2PANDA_STATE_CHECKED);
    if (g_impl->ContextState(g_ctx) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }

    g_ctx = g_impl->CreateContextFromString(config, g_source.data(), argv[argc - 1]);
    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, Handle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND