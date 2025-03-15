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
 *   es2panda_AstNode *(*CreateTemplateElement)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateTemplateElement)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateTemplateElement1)(es2panda_Context *context, char *raw, char *cooked);
 *   es2panda_AstNode *(*UpdateTemplateElement1)(es2panda_Context *context, es2panda_AstNode *original, char *raw,
 *                                               char *cooked);
 *  const char *(*TemplateElementRawConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *  const char *(*TemplateElementCookedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *  bool (*IsTemplateElement)(es2panda_AstNode *ast);
 */

static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { \nlet a = 1;\n }");

static es2panda_AstNode *letStatement = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindLet(es2panda_AstNode *ast)
{
    if (!impl->IsVariableDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindLet);
        return;
    }
    letStatement = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!impl->IsMethodDefinition(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    auto scriptFunc = impl->MethodDefinitionFunction(ctx, ast);
    if (scriptFunc == nullptr ||
        std::string("main") != impl->IdentifierName(ctx, impl->ScriptFunctionId(ctx, scriptFunc))) {
        return;
    }
    mainScriptFunc = scriptFunc;
}

static void changeParent(es2panda_AstNode *child)
{
    impl->AstNodeSetParent(newCtx, child, parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    newCtx = context;
    parNode = node;
    impl->AstNodeIterateConst(context, node, changeParent);
}

/*
 *   PrefixAssertionExpression node {1,string}
 *   is changed to
 *   {2,string}
 */
static bool TPrefixAssertionExpressionHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }

    auto *number = impl->CreateNumberLiteral(context, 1);
    es2panda_AstNode *keyUp = reinterpret_cast<es2panda_AstNode *>(number);

    es2panda_AstNode *type = impl->CreateStringLiteral1(context, const_cast<char *>("add"));

    es2panda_AstNode *originalAssertion = impl->CreatePrefixAssertionExpression(context, keyUp, type);
    PointerIsNullReturnFalse(originalAssertion);

    auto *number1 = impl->CreateNumberLiteral(context, 2);
    es2panda_AstNode *keyUp1 = reinterpret_cast<es2panda_AstNode *>(number1);
    es2panda_AstNode *update = impl->UpdatePrefixAssertionExpression(context, originalAssertion, keyUp1, type);
    PointerIsNullReturnFalse(update);

    const es2panda_AstNode *expr = impl->PrefixAssertionExpressionExprConst(context, update);
    PointerIsNullReturnFalse(expr);

    const es2panda_AstNode *typePart = impl->PrefixAssertionExpressionTypeConst(context, update);
    PointerIsNullReturnFalse(typePart);

    if (!impl->IsPrefixAssertionExpression(update)) {
        std::cerr << "not is PrefixAssertionExpression." << std::endl;
        return false;
    }

    impl->AstNodeForEach(Ast, SetRightParent, context);
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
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

    if (!TPrefixAssertionExpressionHandle(context)) {
        std::cerr << "FAILED TO execute on AfterBind phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
    CheckForErrors("ASM", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    CheckForErrors("BIN", context);
    if (impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }
    impl->DestroyContext(context);
    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
