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
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeSetRange
 * CreateConfig
 * CreateContextFromString
 * CreateIdentifier1
 * CreateSourcePosition
 * CreateSourceRange
 * CreateStringLiteral1
 * DestroyConfig
 * ETSParserDecrementNamespaceNestedRank
 * ETSParserGetImportPathManager
 * ETSParserGetNamespaceNestedRank
 * ETSParserIncrementNamespaceNestedRank
 * ImportPathManagerMarkAsParsed
 * ImportPathManagerResolvePathAPIConst
 * IsObjectExpression
 * ObjectExpressionConvertibleToObjectPattern
 * ObjectExpressionSetTsTypeAnnotation
 * ObjectExpressionTypeAnnotationConst
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_objectExpression = nullptr;

static std::string g_source = R"(
class User {
    data: int = 2;
}
const obj: User = { data: 0 }

function main() { 1 + 2 }
)";

static void FindObjectExpressionLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsObjectExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindObjectExpressionLet);
        return;
    }
    g_objectExpression = ast;
}

/*
 * Test the content of the StatsObjectExpression scene property
 */
static bool StatsObjectExpression(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindObjectExpressionLet);
    if (g_objectExpression == nullptr) {
        return false;
    }

    auto *typeAnnotation = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("c"));
    g_impl->ObjectExpressionSetTsTypeAnnotation(context, g_objectExpression, typeAnnotation);
    es2panda_AstNode *typeAnnotationConst = g_impl->ObjectExpressionTypeAnnotationConst(context, g_objectExpression);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, typeAnnotationConst), "c") != 0) {
        return false;
    }

    return g_impl->ObjectExpressionConvertibleToObjectPattern(context, typeAnnotationConst);
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    uint32_t rank1 = g_impl->ETSParserGetNamespaceNestedRank(context);
    g_impl->ETSParserDecrementNamespaceNestedRank(context);
    g_impl->ETSParserIncrementNamespaceNestedRank(context);
    uint32_t rank2 = g_impl->ETSParserGetNamespaceNestedRank(context);
    if (rank1 != rank2) {
        std::cerr << "rank1 != rank2" << std::endl;
        return false;
    }

    return StatsObjectExpression(context, ast);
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

    g_impl->ImportPathManagerMarkAsParsed(g_ctx, g_impl->ETSParserGetImportPathManager(g_ctx),
                                          const_cast<char *>("./export.ets"));
    auto importPathLiteral = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("./export.ets"));
    g_impl->AstNodeSetRange(g_ctx, importPathLiteral,
                            g_impl->CreateSourceRange(g_ctx, g_impl->CreateSourcePosition(g_ctx, 0, 0),
                                                      g_impl->CreateSourcePosition(g_ctx, 0, 0)));
    auto resolvedPath = g_impl->ImportPathManagerResolvePathAPIConst(
        g_ctx, g_impl->ETSParserGetImportPathManager(g_ctx), argv[argc - 1], importPathLiteral);
    if (strstr(resolvedPath, "export.ets") == nullptr) {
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