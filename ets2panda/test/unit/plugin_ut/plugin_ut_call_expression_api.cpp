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
#include <vector>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"
#include <ir/expression.h>

// NOLINTBEGIN

/**
 * Covered C API List:
 *
 *   es2panda_AstNode *(*CreateCallExpression)(es2panda_Context *context, es2panda_AstNode *callee,
 *                                             es2panda_AstNode **arguments, size_t argumentsLen,
 *                                             es2panda_AstNode *typeParams, bool optional, bool trailingComma);
 *   es2panda_AstNode *(*UpdateCallExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                             es2panda_AstNode *callee, es2panda_AstNode **arguments,
 *                                             size_t argumentsLen, es2panda_AstNode *typeParams, bool optional,
 *                                             bool trailingComma);
 *   es2panda_AstNode *(*CreateCallExpression1)(es2panda_Context *context, es2panda_AstNode *other);
 *   es2panda_AstNode *(*UpdateCallExpression1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *other);
 *   const es2panda_AstNode *(*CallExpressionCalleeConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CallExpressionCallee)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*CallExpressionSetCallee)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                   es2panda_AstNode *callee);
 *   const es2panda_AstNode *(*CallExpressionTypeParamsConst)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CallExpressionTypeParams)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*CallExpressionArgumentsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                      size_t *returnTypeLen);
 *   es2panda_AstNode **(*CallExpressionArguments)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                 size_t *returnTypeLen);
 *   bool (*CallExpressionHasTrailingCommaConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_Signature *(*CallExpressionSignature)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_Signature *(*CallExpressionSignatureConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*CallExpressionSetSignature)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                      es2panda_Signature *signature);
 *   void (*CallExpressionSetTypeParams)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                       es2panda_AstNode *typeParams);
 *   es2panda_Type *(*CallExpressionUncheckedTypeConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*CallExpressionSetUncheckedType)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                          es2panda_Type *type);
 *   void (*CallExpressionSetTrailingBlock)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                          es2panda_AstNode *block);
 *   es2panda_AstNode *(*CallExpressionTrailingBlockConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*CallExpressionSetIsTrailingBlockInNewLine)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                     bool isNewLine);
 *   bool (*CallExpressionIsTrailingBlockInNewLineConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*CallExpressionIsETSConstructorCallConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *
 */

static es2panda_Impl *impl = nullptr;

static es2panda_AstNode *callExpr = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

static void FindCallExpression(es2panda_AstNode *ast)
{
    if (!impl->IsCallExpression(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindCallExpression);
        return;
    }
    callExpr = ast;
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
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    mainScriptFunc = scriptFunc;
}

void GetCallExpressionValue(es2panda_Context *context, es2panda_AstNode *callExpression)
{
    es2panda_AstNode *calleeValue = impl->CallExpressionCallee(context, callExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, calleeValue) << std::endl;
    const es2panda_AstNode *calleeValueConst = impl->CallExpressionCalleeConst(context, callExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(calleeValueConst)) << std::endl;

    es2panda_Signature *signature = impl->CallExpressionSignature(context, callExpression);
    std::cout << signature << std::endl;
    es2panda_Signature *signatureConst = impl->CallExpressionSignatureConst(context, callExpression);
    std::cout << signatureConst << std::endl;

    es2panda_AstNode *typeParams = impl->CallExpressionTypeParams(context, callExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, typeParams) << std::endl;
    const es2panda_AstNode *typeParamsConst = impl->CallExpressionTypeParamsConst(context, callExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(typeParamsConst)) << std::endl;

    es2panda_Type *uncheckedType = impl->CallExpressionUncheckedTypeConst(context, callExpression);
    std::cout << uncheckedType << std::endl;
    es2panda_AstNode *trailingBlock = impl->CallExpressionTrailingBlockConst(context, callExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, trailingBlock) << std::endl;
    size_t argumentsLen = 0;
    es2panda_AstNode **arguments = impl->CallExpressionArguments(context, callExpression, &argumentsLen);
    std::cout << "Number of arguments: " << argumentsLen << std::endl;
    for (size_t i = 0; i < argumentsLen; ++i) {
        std::cout << "Argument " << i << ": " << arguments[i] << std::endl;
    }
    es2panda_AstNode **argumentsConst = impl->CallExpressionArgumentsConst(context, callExpression, &argumentsLen);
    std::cout << "Number of arguments: " << argumentsLen << std::endl;
    for (size_t i = 0; i < argumentsLen; ++i) {
        std::cout << "Argument " << i << ": " << argumentsConst[i] << std::endl;
    }
}

static bool CallExpressionHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    ctx = context;
    impl->AstNodeIterateConst(context, Ast, FindCallExpression);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || callExpr == nullptr) {
        return false;
    }
    const char *stringName = "add";
    es2panda_AstNode *callee = impl->CreateStringLiteral1(context, const_cast<char *>(stringName));
    es2panda_AstNode *arg1 = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 4));
    es2panda_AstNode *arg2 = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 5));
    es2panda_AstNode *arguments[] = {arg1, arg2};
    es2panda_AstNode *callExpression = impl->CreateCallExpression(context, callee, arguments, 2, nullptr, true, true);
    std::cout << impl->AstNodeDumpJSONConst(context, callExpression) << std::endl;

    const char *stringName1 = "food";
    es2panda_AstNode *setCallee = impl->CreateStringLiteral1(context, const_cast<char *>(stringName1));
    impl->CallExpressionSetCallee(context, callExpression, setCallee);
    es2panda_SignatureInfo *signatureInfo = nullptr;
    es2panda_Type *doubleType1 = impl->CreateDoubleType1(context, 6);
    es2panda_Signature *signatureInit = impl->CreateSignature(context, signatureInfo, doubleType1, mainScriptFunc);
    impl->CallExpressionSetSignature(context, callExpression, signatureInit);
    es2panda_AstNode *numberType = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 6));
    impl->CallExpressionSetTypeParams(context, callExpression, numberType);
    impl->CallExpressionSetUncheckedType(context, callExpression, doubleType1);
    const char *stringName2 = "TrailingBlock";
    es2panda_AstNode *trailingBlock = impl->CreateStringLiteral1(context, const_cast<char *>(stringName2));
    impl->CallExpressionSetTrailingBlock(context, callExpression, trailingBlock);
    impl->CallExpressionSetIsTrailingBlockInNewLine(context, callExpression, true);

    GetCallExpressionValue(context, callExpression);
    if (!impl->CallExpressionHasTrailingCommaConst(context, callExpression) ||
        !impl->CallExpressionIsTrailingBlockInNewLineConst(context, callExpression) ||
        impl->CallExpressionIsETSConstructorCallConst(context, callExpression)) {
        return false;
    }
    const char *updateName = "update";
    es2panda_AstNode *updateCallee = impl->CreateStringLiteral1(context, const_cast<char *>(updateName));
    es2panda_AstNode *updateCallExpression =
        impl->UpdateCallExpression(context, callExpression, updateCallee, arguments, 2, nullptr, false, false);
    std::cout << impl->AstNodeDumpJSONConst(context, updateCallExpression) << std::endl;
    es2panda_AstNode *callExpression1 = impl->CreateCallExpression1(context, updateCallExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, callExpression1) << std::endl;
    es2panda_AstNode *updateCallExpression1 =
        impl->UpdateCallExpression1(context, callExpression1, updateCallExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, updateCallExpression1) << std::endl;
    return true;
}

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return 1;
    }

    if (GetImpl() == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }
    impl = GetImpl();
    std::cout << "LOAD SUCCESS" << std::endl;
    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromFile(config, argv[argc - 1]);
    if (context != nullptr) {
        std::cout << "CREATE CONTEXT SUCCESS" << std::endl;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!CallExpressionHandle(context)) {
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
