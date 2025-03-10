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
 *    bool (*IsETSNewClassInstanceExpression)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateETSNewClassInstanceExpression)(es2panda_Context *context,es2panda_AstNode *original,
 *                                                             es2panda_AstNode **arguments, size_t argumentsLen);
 *    es2panda_AstNode *(*UpdateETSNewClassInstanceExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                             es2panda_AstNode *typeReference,
 *                                                             es2panda_AstNode **arguments, size_t argumentsLen,
 *                                                             size_t argumentsLen, es2panda_AstNode *classDefinition);
 *    es2panda_AstNode *(*CreateETSNewClassInstanceExpression1)(es2panda_Context *context, es2panda_AstNode *other);
 *    es2panda_AstNode *(*UpdateETSNewClassInstanceExpression1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                              es2panda_AstNode *other);
 *    es2panda_AstNode *(*ETSNewClassInstanceExpressionGetTypeRefConst)(es2panda_Context *context,
 *                                                                      es2panda_AstNode *classInstance);
 *    es2panda_AstNode **(*ETSNewClassInstanceExpressionGetArgumentsConst)(es2panda_Context *context,
 *                                                                         es2panda_AstNode *classInstance,
 *                                                                         size_t *returnTypeLen);
 *    void (*ETSNewClassInstanceExpressionSetArguments)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                      es2panda_AstNode **arguments, size_t argumentsLen);
 *    es2panda_Signature *(*ETSNewClassInstanceExpressionGetSignatureConst)(es2panda_Context *context,
 *                                                                          es2panda_AstNode *classInstance);
 *    void (*ETSNewClassInstanceExpressionSetSignature)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                      es2panda_Signature *signature);
 *    void (*ETSNewClassInstanceExpressionAddToArgumentsFront)(es2panda_Context *context,
 *                                                             es2panda_AstNode *classInstance,es2panda_AstNode *expr);
 *    bool (*ETSNewClassInstanceExpressionTypeIsAllowedForInstantiation)(es2panda_Context *context,
 *                                                                       es2panda_AstNode *classInstance,
 *                                                                       es2panda_Type *type);
 *    bool (*IsETSClassLiteral)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateETSClassLiteral)(es2panda_Context *context, es2panda_AstNode *expr);
 *    es2panda_AstNode *(*UpdateETSClassLiteral)(es2panda_Context *context, es2panda_AstNode *original,
 *                                               es2panda_AstNode *expr);
 *    es2panda_AstNode *(*ETSClassLiteralExprConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *
 **/

static es2panda_Impl *impl = nullptr;

static bool TestETSNewClassInstanceExpression(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsETSNewClassInstanceExpression(classInstance)) {
        return false;
    }
    auto actualTypeRef = impl->ETSNewClassInstanceExpressionGetTypeRefConst(context, classInstance);
    if (actualTypeRef == nullptr) {
        return false;
    }
    size_t actualArgsLen = 0;
    es2panda_AstNode **actualArgs = impl->ETSNewClassInstanceExpressionGetArgumentsConst(context, classInstance,
                                                                                         &actualArgsLen);
    std::cout << actualArgsLen << std::endl;

    for (size_t i = 0; i < actualArgsLen; ++i) {
        std::cout << "Arg " << i << ": " << impl->AstNodeDumpJSONConst(context, actualArgs[i]) << std::endl;
    }

    impl->ETSNewClassInstanceExpressionSetArguments(context, classInstance, actualArgs, actualArgsLen);
    es2panda_Signature *signature = nullptr;
    impl->ETSNewClassInstanceExpressionSetSignature(context, classInstance, signature);
    auto signature1 = impl->ETSNewClassInstanceExpressionGetSignatureConst(context, classInstance);
    std::cout << signature1 << std::endl;

    size_t actualArgsLen1 = 0;
    es2panda_AstNode **actualArgs1 = impl->ETSNewClassInstanceExpressionGetArgumentsConst(context, classInstance,
                                                                                          &actualArgsLen1);
    std::cout << actualArgs1 << std::endl;

    es2panda_AstNode *newArg = impl->CreateNumberLiteral(context, 10.0);
    impl->ETSNewClassInstanceExpressionAddToArgumentsFront(context, classInstance, newArg);

    size_t updatedArgsLen = 0;
    es2panda_AstNode **updatedArgs = impl->ETSNewClassInstanceExpressionGetArgumentsConst(context, classInstance,
                                                                                          &updatedArgsLen);
    std::cout << updatedArgsLen << std::endl;

    for (size_t i = 0; i < updatedArgsLen; ++i) {
        std::cout << "Arg " << i << ": " << impl->AstNodeDumpJSONConst(context, updatedArgs[i]) << std::endl;
    }
    if (updatedArgsLen != actualArgsLen1 + 1) {
        return false;
    }

    if (!impl->IsNumberLiteral(updatedArgs[0])) {
        return false;
    }
    es2panda_Type *numberType = impl->CreateNumberType(context);
    bool isAllowed = impl->ETSNewClassInstanceExpressionTypeIsAllowedForInstantiation(context, classInstance,
                                                                                      numberType);
    std::cout << isAllowed << std::endl;

    return true;
}

/*
 *    "ETSClassLiteral exprname: TestClass"
 *    is changed to
 *    "ETSClassLiteral exprname: UpdatedClass"
 */
static bool CreateAndUpdateETSClassLiteral(es2panda_Context *context)
{
    es2panda_AstNode *exprNode = impl->CreateIdentifier1(context, const_cast<char *>("TestClass"));
    es2panda_AstNode *classLiteralNode = impl->CreateETSClassLiteral(context, exprNode);

    if (classLiteralNode == nullptr) {
        return false;
    }
    if (!impl->IsETSClassLiteral(classLiteralNode)) {
        return false;
    }

    es2panda_AstNode *expr = impl->ETSClassLiteralExprConst(context, classLiteralNode);
    if (expr == nullptr) {
        return false;
    }
    es2panda_AstNode *newExprNode = impl->CreateIdentifier1(context, const_cast<char *>("UpdatedClass"));
    es2panda_AstNode *updatedClassLiteralNode = impl->UpdateETSClassLiteral(context, classLiteralNode, newExprNode);
    if (updatedClassLiteralNode == nullptr) {
        return false;
    }
    es2panda_AstNode *updatedExpr = impl->ETSClassLiteralExprConst(context, updatedClassLiteralNode);
    if (updatedExpr == nullptr) {
        return false;
    }

    return true;
}

/*
 *    "ETSNewClassInstanceExpression exprname: OriginalClass"
 *    is changed to
 *    "ETSNewClassInstanceExpression exprname: UpdatedInstance"
 */
static bool CreateAndUpdateETSNewClassInstanceExpression(es2panda_Context *context)
{
    es2panda_AstNode *origTypeName = impl->CreateIdentifier1(context, const_cast<char *>("OriginalClass"));
    es2panda_AstNode *origTypeRef = impl->CreateTSTypeReference(context, origTypeName, nullptr);
    es2panda_AstNode *argNode = impl->CreateNumberLiteral(context, 5.0);
    es2panda_AstNode *args[] = {argNode};
    size_t argsLen = 1;
    es2panda_AstNode *origInstance = impl->CreateETSNewClassInstanceExpression(context, origTypeRef, args, argsLen);
    TestETSNewClassInstanceExpression(context, origInstance);

    es2panda_AstNode *newTypeName = impl->CreateIdentifier1(context, const_cast<char *>("UpdatedClass"));
    es2panda_AstNode *newTypeRef = impl->CreateTSTypeReference(context, newTypeName, nullptr);
    es2panda_AstNode *newArg1 = impl->CreateStringLiteral1(context, const_cast<char *>("test"));
    es2panda_AstNode *newArg2 = impl->CreateBooleanLiteral(context, true);
    es2panda_AstNode *newArgs[] = {newArg1, newArg2};
    size_t newArgsLen = 2;
    es2panda_AstNode *updatedInstance = impl->UpdateETSNewClassInstanceExpression(context, origInstance, newTypeRef,
                                                                                  newArgs, newArgsLen);
    TestETSNewClassInstanceExpression(context, updatedInstance);

    es2panda_AstNode *clonedInstance = impl->CreateETSNewClassInstanceExpression1(context, updatedInstance);
    TestETSNewClassInstanceExpression(context, clonedInstance);

    es2panda_AstNode *otherTypeName = impl->CreateIdentifier1(context, const_cast<char *>("OtherClass"));
    es2panda_AstNode *otherTypeRef = impl->CreateTSTypeReference(context, otherTypeName, nullptr);
    es2panda_AstNode *otherInstance = impl->CreateETSNewClassInstanceExpression(context, otherTypeRef, newArgs,
                                                                                newArgsLen);
    es2panda_AstNode *updatedInstance1 = impl->UpdateETSNewClassInstanceExpression1(context, clonedInstance,
                                                                                    otherInstance);
    TestETSNewClassInstanceExpression(context, updatedInstance1);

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
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromFile(config, argv[argc - 1]);
    if (context == nullptr) {
        return NULLPTR_CONTEXT_ERROR_CODE;
    }
    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);
    if (!CreateAndUpdateETSNewClassInstanceExpression(context)) {
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);
    if (!CreateAndUpdateETSClassLiteral(context)) {
        return TEST_ERROR_CODE;
    }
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