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
 *   bool (*IsTSAsExpression)(es2panda_AstNode *ast);
 *   const es2panda_AstNode *(*TSAsExpressionExprConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TSAsExpressionExpr)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*TSAsExpressionIsConstConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*TSAsExpressionSetUncheckedCast)(es2panda_Context *context, es2panda_AstNode *classInstance, bool isUncheckedCast);
 *
 */
static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { let someValue: any = 'hello'; }");

static es2panda_AstNode *tsaStatement = nullptr;
static es2panda_Context *ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindTSAsExpression(es2panda_AstNode *ast)
{
    if (!impl->IsTSAsExpression(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindTSAsExpression);
        return;
    }
    tsaStatement = ast;
}

static bool TestTSAsExpression(es2panda_Context *context)
{
    // get expr of TSAExpression
    es2panda_AstNode *tsaExpr = impl->TSAsExpressionExpr(context, tsaStatement);
    if (tsaExpr == nullptr) {
        std::cout << "tsaExpr is nullptr." << std::endl;
        return false;
    }
    bool isConst = impl->TSAsExpressionIsConstConst(context, tsaStatement);
    if (isConst) {
        std::cout << "TSAsExpressionIsConstConst TSA Expression should not be const." << std::endl;
        return false;
    }

    const es2panda_AstNode * constTsaExpr = impl->TSAsExpressionExprConst(context, tsaStatement);
    if (constTsaExpr == nullptr) {
        std::cout << "TSAsExpressionExprConst is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode * nodeTsaExpr = impl->TSAsExpressionExpr(context, tsaStatement);
    if (nodeTsaExpr == nullptr) {
        std::cout << "TSAsExpressionExpr is nullptr." << std::endl;
        return false;
    }

    return true;
}

static bool APIHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindTSAsExpression);
    if (tsaStatement == nullptr) {
        return false;
    }
    if (!TestTSAsExpression(context)) {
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
    auto context = impl->CreateContextFromFile(config,  argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    if (!APIHandle(context)) {
        std::cerr << "FAILED TO execute on AfterParsed phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!APIHandle(context)) {
        std::cerr << "FAILED TO execute on AfterBind phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    if (!APIHandle(context)) {
        std::cerr << "FAILED TO execute on AfterChecked phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    if (!APIHandle(context)) {
        std::cerr << "FAILED TO execute on AfterLowered phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->DestroyConfig(config);
    return 0;
}
// NOLINTEND
