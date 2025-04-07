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
 *   AllocMemory
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeRebind
 *   AstNodeRecheck
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   ContextState
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   CreateObjectExpression
 *   CreateProperty
 *   CreateStringLiteralType
 *   DestroyConfig
 *   DestroyContext
 *   IsObjectExpression
 *   ObjectExpressionIsDeclarationConst
 *   ObjectExpressionIsOptionalConst
 *   ObjectExpressionPreferredTypeConst
 *   ObjectExpressionPropertiesConst
 *   ObjectExpressionSetDeclaration
 *   ObjectExpressionSetOptional
 *   ObjectExpressionSetPreferredType
 *   ObjectExpressionSetTsTypeAnnotation
 *   ObjectExpressionTypeAnnotationConst
 *   ObjectExpressionValidateExpression
 *   ProceedToState
 *   UpdateObjectExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *objectExpression = nullptr;
static bool g_isFound = false;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static std::string source = R"(
class User {
    data: int = 2;
}
const obj: User = { data: 0 }
)";

static void FindObjectExpressionLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsObjectExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindObjectExpressionLet);
        return;
    }
    objectExpression = ast;
}

/*
 *  Test the CreateObjectExpressionHandle scene contents
 */
es2panda_AstNode *CreateObjectExpressionHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsObjectExpression(ast)) {
        auto *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("data"));
        auto *value = g_impl->CreateNumberLiteral(g_ctx, 1);
        auto property = g_impl->CreateProperty(g_ctx, key, value);
        g_impl->AstNodeSetParent(g_ctx, key, property);
        g_impl->AstNodeSetParent(g_ctx, value, property);
        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        properties[0] = property;
        auto obj = g_impl->CreateObjectExpression(g_ctx, AST_NODE_TYPE_OBJECT_EXPRESSION, properties, 1, false);
        g_impl->AstNodeSetParent(g_ctx, property, obj);
        g_isFound = true;
        return obj;
    }
    return ast;
}

/*
 *  Test the UpdateObjectExpressionHandle scene contents
 */
es2panda_AstNode *UpdateObjectExpressionHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsObjectExpression(ast)) {
        auto *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("data"));
        auto *value = g_impl->CreateNumberLiteral(g_ctx, 2);
        auto property = g_impl->CreateProperty(g_ctx, key, value);
        g_impl->AstNodeSetParent(g_ctx, key, property);
        g_impl->AstNodeSetParent(g_ctx, value, property);
        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        properties[0] = property;
        auto obj = g_impl->UpdateObjectExpression(g_ctx, ast, AST_NODE_TYPE_OBJECT_EXPRESSION, properties, 1, false);
        g_impl->AstNodeSetParent(g_ctx, property, obj);
        g_isFound = true;
        return obj;
    }
    return ast;
}

/*
 *  Test the content of the StatsObjectExpression scene property
 */
static bool StatsObjectExpression(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    size_t typeLen = 2;
    es2panda_AstNode **argument = g_impl->ObjectExpressionPropertiesConst(context, objectExpression, &typeLen);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *argument), "data: 2") != 0) {
        return false;
    }
    g_impl->ObjectExpressionSetOptional(context, objectExpression, true);
    if (!g_impl->ObjectExpressionIsOptionalConst(context, objectExpression)) {
        return false;
    }

    g_impl->ObjectExpressionSetDeclaration(context, objectExpression);
    if (!g_impl->ObjectExpressionIsDeclarationConst(context, objectExpression)) {
        return false;
    }

    auto *prefer = g_impl->CreateStringLiteralType(g_ctx, const_cast<char *>("b"));
    g_impl->ObjectExpressionSetPreferredType(context, objectExpression, prefer);
    es2panda_Type *preferred = g_impl->ObjectExpressionPreferredTypeConst(context, objectExpression);
    if (!preferred) {
        return false;
    }

    auto *typeAnnotation = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("c"));
    g_impl->ObjectExpressionSetTsTypeAnnotation(context, objectExpression, typeAnnotation);
    es2panda_AstNode *typeAnnotationConst = g_impl->ObjectExpressionTypeAnnotationConst(context, objectExpression);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, typeAnnotationConst), "c") != 0) {
        return false;
    }

    es2panda_ValidationInfo *validate = g_impl->ObjectExpressionValidateExpression(context, objectExpression);
    if (!validate) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateObjectExpressionHandle,
                                                const_cast<char *>("CreateObjectExpressionHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindObjectExpressionLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("data: 1") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateObjectExpressionHandle,
                                                const_cast<char *>("UpdateObjectExpressionHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindObjectExpressionLet);

    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("data: 2") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    if (!StatsObjectExpression(context, ast)) {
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
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND