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
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 *   es2panda_AstNode *(*CreateTSAnyKeyword)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateTSAnyKeyword)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateTSArrayType)(es2panda_Context *context, es2panda_AstNode *elementType);
 *   es2panda_AstNode *(*CreateTSBigintKeyword)(es2panda_Context *context);
 *   es2panda_AstNode *(*CreateTSArrayType)(es2panda_Context *context, es2panda_AstNode *elementType);
 *   const es2panda_AstNode *(*TSArrayTypeElementTypeConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *
 */
static es2panda_Impl *impl = nullptr;
static auto source = std::string("function main() { 1 + 2 }");
static es2panda_AstNode *binExpr = nullptr;
static es2panda_Context *ctx = nullptr;
es2panda_AstNode *parNode;
es2panda_Context *newCtx;

static void FindBinaryExpression(es2panda_AstNode *ast)
{
    if (!impl->IsBinaryExpression(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindBinaryExpression);
        return;
    }
    binExpr = ast;
}

static bool TestTSBooleanKeyword(es2panda_Context *context)
{
    es2panda_AstNode *newKeyword = impl->CreateTSBooleanKeyword(context);
    std::cout << "CreateTSBooleanKeyword newKeyword" << std::endl;
    std::cout << impl->AstNodeDumpJSONConst(context, newKeyword) << std::endl;
    if (newKeyword == nullptr) {
        std::cout << "CreateTSBooleanKeyword failed" << std::endl;
        return false;
    }
    return true;
}

static bool TestTSBigintKeyword(es2panda_Context *context)
{
    es2panda_AstNode *newKeyword = impl->CreateTSBigintKeyword(context);
    std::cout << impl->AstNodeDumpJSONConst(context, newKeyword) << std::endl;
    if (newKeyword == nullptr) {
        std::cout << "create TSBigintKeyword failed" << std::endl;
        return false;
    }
    return true;
}
static bool TestTSKeyword(es2panda_Context *context)
{
    es2panda_AstNode *newKeyword = impl->CreateTSAnyKeyword(context);
    if (newKeyword == nullptr) {
        return false;
    }
    // update keyword
    es2panda_AstNode *newKeyword2 = impl->UpdateTSAnyKeyword(context, newKeyword);
    if (newKeyword2 == nullptr) {
        return false;
    }
    return true;
}

static bool TestTSArrayType(es2panda_Context *context)
{
    es2panda_AstNode *newArrayType = impl->CreateTSArrayType(context, binExpr);
    if (newArrayType == nullptr) {
        std::cout << "create TSArrayType failed" << std::endl;
        return false;
    }
    // TSArrayTypeElementTypeConst
    const es2panda_AstNode *nodeType = impl->TSArrayTypeElementTypeConst(context, newArrayType);
    if (nodeType == nullptr) {
        std::cout << "TSArrayTypeElementTypeConst failed" << std::endl;
        return false;
    }
    return true;
}

static bool VariableHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindBinaryExpression);
    if (binExpr == nullptr) {
        return false;
    }
    if (!TestTSBooleanKeyword(context)) {
        return false;
    }
    if (!TestTSBigintKeyword(context)) {
        return false;
    }
    if (!TestTSKeyword(context)) {
        return false;
    }
    if (!TestTSArrayType(context)) {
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
    impl = GetImpl();

    const char **args = const_cast<const char **>(&(argv[1]));
    std::cout << args << std::endl;
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    if (!VariableHandle(context)) {
        std::cerr << "FAILED TO execute on Checked phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    impl->DestroyConfig(config);
    return 0;
}
// NOLINTEND
