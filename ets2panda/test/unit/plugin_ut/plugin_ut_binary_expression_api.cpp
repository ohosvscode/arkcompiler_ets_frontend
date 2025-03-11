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
 *   es2panda_AstNode *(*CreateBinaryExpression)(es2panda_Context *context, es2panda_AstNode *left,
 *                                               es2panda_AstNode *right, Es2pandaTokenType operatorType);
 *   es2panda_AstNode *(*UpdateBinaryExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                               es2panda_AstNode *left, es2panda_AstNode *right,
 *                                               Es2pandaTokenType operatorType);
 *   bool (*IsBinaryExpression)(es2panda_AstNode *ast);
 *   const es2panda_AstNode *(*BinaryExpressionLeftConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*BinaryExpressionLeft)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*BinaryExpressionRightConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*BinaryExpressionRight)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   Es2pandaTokenType (*BinaryExpressionOperatorTypeConst)(es2panda_Context *context,
 *                                                          es2panda_AstNode *classInstance);
 *   bool (*BinaryExpressionIsLogicalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*BinaryExpressionIsLogicalExtendedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*BinaryExpressionIsBitwiseConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*BinaryExpressionIsArithmeticConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*BinaryExpressionSetLeft)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                   es2panda_AstNode *expr);
 *   void (*BinaryExpressionSetRight)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                    es2panda_AstNode *expr);
 *   void (*BinaryExpressionSetResult)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                     es2panda_AstNode *expr);
 *   void (*BinaryExpressionSetOperator)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                       Es2pandaTokenType operatorType);
 *   es2panda_Type *(*BinaryExpressionOperationType)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*BinaryExpressionSetOperationType)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                            es2panda_Type *operationType);
 *   const es2panda_Type *(*BinaryExpressionOperationTypeConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*BinaryExpressionResult)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*BinaryExpressionResultConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *
 */

static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { 1 + 2 }");

static es2panda_AstNode *binExpr = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

static void FindBinaryExpression(es2panda_AstNode *ast)
{
    if (!impl->IsBinaryExpression(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindBinaryExpression);
        return;
    }
    binExpr = ast;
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

void GetBinaryExpressionValue(es2panda_Context *context, es2panda_AstNode *binExpression)
{
    es2panda_AstNode *resultLeftValue = impl->BinaryExpressionLeft(context, binExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, resultLeftValue) << std::endl;
    const es2panda_AstNode *resultLeftConst = impl->BinaryExpressionLeftConst(context, binExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(resultLeftConst)) << std::endl;

    es2panda_AstNode *resultRightValue = impl->BinaryExpressionRight(context, binExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, resultRightValue) << std::endl;
    const es2panda_AstNode *resultRightConst = impl->BinaryExpressionRightConst(context, binExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(resultRightConst)) << std::endl;

    es2panda_AstNode *resultValue = impl->BinaryExpressionResult(context, binExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, resultValue) << std::endl;
    const es2panda_AstNode *resultConst = impl->BinaryExpressionResultConst(context, binExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(resultConst)) << std::endl;

    Es2pandaTokenType operatorType = impl->BinaryExpressionOperatorTypeConst(context, binExpression);
    std::cout << operatorType << std::endl;

    es2panda_Type *operationType = impl->BinaryExpressionOperationType(context, binExpression);
    std::cout << operationType << std::endl;
    const es2panda_Type *operationTypeConst = impl->BinaryExpressionOperationTypeConst(context, binExpression);
    std::cout << const_cast<es2panda_Type *>(operationTypeConst) << std::endl;
}

static bool BinaryExpressionHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    ctx = context;
    impl->AstNodeIterateConst(context, Ast, FindBinaryExpression);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || binExpr == nullptr) {
        return false;
    }
    es2panda_AstNode *left = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 4));
    es2panda_AstNode *right = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 5));
    Es2pandaTokenType operatorType = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_LESS_THAN;
    es2panda_AstNode *binExpression = impl->CreateBinaryExpression(context, left, right, operatorType);
    std::cout << impl->AstNodeDumpJSONConst(context, binExpression) << std::endl;
    es2panda_AstNode *leftValue = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 8));
    impl->BinaryExpressionSetLeft(context, binExpression, leftValue);
    es2panda_AstNode *rightValue = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 7));
    impl->BinaryExpressionSetRight(context, binExpression, rightValue);
    es2panda_AstNode *result = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 15));
    impl->BinaryExpressionSetResult(context, binExpression, result);
    Es2pandaTokenType operatorValue = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_GREATER_THAN;
    impl->BinaryExpressionSetOperator(context, binExpression, operatorValue);
    es2panda_Type *doubleType = impl->CreateDoubleType(context);
    impl->BinaryExpressionSetOperationType(context, binExpression, doubleType);
    std::cout << impl->AstNodeDumpJSONConst(context, binExpression) << std::endl;
    GetBinaryExpressionValue(context, binExpression);
    Es2pandaTokenType value = static_cast<Es2pandaTokenType>(ark::es2panda::lexer::TokenType::PUNCTUATOR_LOGICAL_AND);
    impl->BinaryExpressionSetOperator(context, binExpression, value);
    if (!impl->BinaryExpressionIsLogicalConst(context, binExpression)) {
        return false;
    }
    if (!impl->BinaryExpressionIsLogicalExtendedConst(context, binExpression)) {
        return false;
    }
    Es2pandaTokenType value1 = static_cast<Es2pandaTokenType>(ark::es2panda::lexer::TokenType::PUNCTUATOR_BITWISE_OR);
    impl->BinaryExpressionSetOperator(context, binExpression, value1);
    if (!impl->BinaryExpressionIsBitwiseConst(context, binExpression)) {
        return false;
    }
    if (!impl->BinaryExpressionIsArithmeticConst(context, binExpression)) {
        return false;
    }
    es2panda_AstNode *leftUpdate = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 11));
    es2panda_AstNode *rightUpdate = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 12));
    Es2pandaTokenType operatorUpdate = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_LESS_THAN;
    es2panda_AstNode *binExpressionUpdate =
        impl->UpdateBinaryExpression(context, binExpression, leftUpdate, rightUpdate, operatorUpdate);
    std::cout << impl->AstNodeDumpJSONConst(context, binExpressionUpdate) << std::endl;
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
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context != nullptr) {
        std::cout << "CREATE CONTEXT SUCCESS" << std::endl;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!BinaryExpressionHandle(context)) {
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
