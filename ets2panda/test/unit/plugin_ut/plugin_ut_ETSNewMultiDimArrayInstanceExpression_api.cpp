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
 * *Covered C API List:
 *    bool (*IsETSNewMultiDimArrayInstanceExpression)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateETSNewMultiDimArrayInstanceExpression)(es2panda_Context *context,
 *                                                                    es2panda_AstNode *typeReference,
 *                                                                    es2panda_AstNode **dimensions,
 *                                                                    size_t dimensionsLen);
 *    es2panda_AstNode *(*UpdateETSNewMultiDimArrayInstanceExpression)(es2panda_Context *context,
 *                                                                     es2panda_AstNode *original,
 *                                                                     es2panda_AstNode *typeReference,
 *                                                                     es2panda_AstNode **dimensions,
 *                                                                    size_t dimensionsLen);
 *    es2panda_AstNode *(*CreateETSNewMultiDimArrayInstanceExpression1)(es2panda_Context *context,
 *                                                                      es2panda_AstNode *other);
 *    es2panda_AstNode *(*UpdateETSNewMultiDimArrayInstanceExpression1)(es2panda_Context *context,
 *                                                                      es2panda_AstNode *original,
 *                                                                      es2panda_AstNode *other);
 *    es2panda_AstNode *(*ETSNewMultiDimArrayInstanceExpressionTypeReference)(es2panda_Context *context,
 *                                                                            es2panda_AstNode *classInstance);
 *    const es2panda_AstNode *(*ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst)(es2panda_Context *context,
 *                                                                                     es2panda_AstNode *classInstance);
 *    es2panda_AstNode **(*ETSNewMultiDimArrayInstanceExpressionDimensions)(es2panda_Context *context,
 *                                                                          es2panda_AstNode *classInstance,
 *                                                                          size_t *returnTypeLen);
 *    es2panda_AstNode **(*ETSNewMultiDimArrayInstanceExpressionDimensionsConst)(es2panda_Context *context,
 *                                                                               es2panda_AstNode *classInstance,
 *                                                                               size_t *returnTypeLen);
 *    es2panda_Signature *(*ETSNewMultiDimArrayInstanceExpressionSignature)(es2panda_Context *context,
 *                                                                          es2panda_AstNode *classInstance);
 *    const es2panda_Signature *(*ETSNewMultiDimArrayInstanceExpressionSignatureConst)(es2panda_Context *context,
 *                                                                                     es2panda_AstNode *classInstance);
 *    void (*ETSNewMultiDimArrayInstanceExpressionSetSignature)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance,
 *                                                              es2panda_Signature *signature);
 *    bool (*IsETSLaunchExpression)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateETSLaunchExpression)(es2panda_Context *context, es2panda_AstNode *expr);
 *    es2panda_AstNode *(*UpdateETSLaunchExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                   es2panda_AstNode *expr);
 *    const es2panda_AstNode *(*ETSLaunchExpressionCallConst)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance);
 *
 **/

static es2panda_Impl *impl = nullptr;

static void PrintAstNode(es2panda_Context *context, const es2panda_AstNode *node)
{
    es2panda_AstNode *nonConstNode = const_cast<es2panda_AstNode *>(node);
    std::cout << impl->AstNodeDumpJSONConst(context, nonConstNode) << std::endl;
}

static bool TestETSNewMultiDimArrayInstanceExpression(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsETSNewMultiDimArrayInstanceExpression(classInstance)) {
        return false;
    }
    es2panda_AstNode *typeReference = impl->ETSNewMultiDimArrayInstanceExpressionTypeReference(context, classInstance);
    if (typeReference == nullptr) {
        return false;
    }

    const es2panda_AstNode *typeReConst = impl->ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst(context,
                                                                                                        classInstance);
    if (typeReConst == nullptr) {
        return false;
    }
    size_t dimensionsLen = 0;
    es2panda_AstNode **dimensions = impl->ETSNewMultiDimArrayInstanceExpressionDimensions(context, classInstance,
                                                                                          &dimensionsLen);
    if (!dimensions) {
        return false;
    }
    for (size_t i = 0; i < dimensionsLen; i++) {
        PrintAstNode(context, dimensions[i]);
    }

    es2panda_AstNode **dimeConst = impl->ETSNewMultiDimArrayInstanceExpressionDimensionsConst(context, classInstance,
                                                                                              &dimensionsLen);
    if (!dimeConst) {
        return false;
    }
    for (size_t i = 0; i < dimensionsLen; i++) {
        PrintAstNode(context, dimeConst[i]);
    }
    es2panda_Signature *sig1 = impl->ETSNewMultiDimArrayInstanceExpressionSignature(context, classInstance);
    if (sig1 == nullptr) {
        return false;
    }
    const es2panda_Signature *sig2 = impl->ETSNewMultiDimArrayInstanceExpressionSignatureConst(context, classInstance);
    if (sig2 == nullptr) {
        return false;
    }
    es2panda_Signature *signature = nullptr;
    impl->ETSNewMultiDimArrayInstanceExpressionSetSignature(context, classInstance, signature);

    return true;
}

static bool TestETSLaunchExpression(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsETSLaunchExpression(classInstance)) {
        return false;
    }
    const es2panda_AstNode *callExpr = impl->ETSLaunchExpressionCallConst(context, classInstance);
    if (callExpr == nullptr) {
        return false;
    }
    PrintAstNode(context, callExpr);
    return true;
}

/*
 *   ETSLaunchExpression:"TestClass"
 *   is changed to
 *  ETSLaunchExpression: "UpdatedLaunchExpr"
 */
static bool CreateAndUpdateETSLaunchExpression(es2panda_Context *context)
{
    es2panda_AstNode *exprNode = impl->CreateIdentifier1(context, const_cast<char *>("TestClass"));
    es2panda_AstNode *classLiteralNode = impl->CreateETSClassLiteral(context, exprNode);
    es2panda_AstNode *expr = impl->ETSClassLiteralExprConst(context, classLiteralNode);
    es2panda_AstNode *launchExpr = impl->CreateETSLaunchExpression(context, expr);
    if (launchExpr == nullptr) {
        return false;
    }
    TestETSLaunchExpression(context, launchExpr);

    es2panda_AstNode *exprNode1 = impl->CreateIdentifier1(context, const_cast<char *>("UpdatedLaunchExpr"));
    es2panda_AstNode *classLiteralNode1 = impl->CreateETSClassLiteral(context, exprNode1);
    es2panda_AstNode *newExpr = impl->ETSClassLiteralExprConst(context, classLiteralNode1);
    es2panda_AstNode *updatedLaunchExpr = impl->UpdateETSLaunchExpression(context, launchExpr, newExpr);
    if (updatedLaunchExpr == nullptr) {
        return false;
    }
    TestETSLaunchExpression(context, updatedLaunchExpr);
    return true;
}

/*
 *   ETSNewMultiDimArrayInstanceExpression: "void"
 *   is changed to
 *   ETSNewMultiDimArrayInstanceExpression: "int"
 */
static bool CreateAndUpdateETSNewMultiDimArrayInstanceExpression(es2panda_Context *context)
{
    std::string returnTypeName = "void";
    auto *memForReturnType = static_cast<char *>(impl->AllocMemory(context, returnTypeName.size() + 1, 1));
    std::copy_n(returnTypeName.c_str(), returnTypeName.size() + 1, memForReturnType);
    es2panda_AstNode *returnTypeAnnotation = impl->CreateIdentifier1(context, memForReturnType);
    es2panda_AstNode *newArg1 = impl->CreateStringLiteral1(context, const_cast<char *>("test"));
    es2panda_AstNode *newArg2 = impl->CreateBooleanLiteral(context, true);
    es2panda_AstNode *newArgs[] = {newArg1, newArg2};
    size_t newArgsLen = 2;
    es2panda_AstNode *newArrayInstan = impl->CreateETSNewMultiDimArrayInstanceExpression(context, returnTypeAnnotation,
                                                                                         newArgs, newArgsLen);
    if (newArrayInstan == nullptr) {
        return false;
    }
    TestETSNewMultiDimArrayInstanceExpression(context, newArrayInstan);
    std::string newReturnTypeName = "int";
    auto *newMemForReturnType = static_cast<char *>(impl->AllocMemory(context, newReturnTypeName.size() + 1, 1));
    std::copy_n(newReturnTypeName.c_str(), newReturnTypeName.size() + 1, newMemForReturnType);
    es2panda_AstNode *newReturnTypeAnnotation = impl->CreateIdentifier1(context, newMemForReturnType);
    es2panda_AstNode *upInstance = impl->UpdateETSNewMultiDimArrayInstanceExpression(
        context, newArrayInstan, newReturnTypeAnnotation, newArgs, newArgsLen);
    if (upInstance == nullptr) {
        return false;
    }
    TestETSNewMultiDimArrayInstanceExpression(context, upInstance);

    es2panda_AstNode *newArrayInstance1 = impl->CreateETSNewMultiDimArrayInstanceExpression1(context, upInstance);
    if (newArrayInstance1 == nullptr) {
        return false;
    }
    TestETSNewMultiDimArrayInstanceExpression(context, newArrayInstance1);

    es2panda_AstNode *upInstance1 = impl->UpdateETSNewMultiDimArrayInstanceExpression1(context, returnTypeAnnotation,
                                                                                       newArrayInstance1);
    if (upInstance1 == nullptr) {
        return false;
    }
    TestETSNewMultiDimArrayInstanceExpression(context, upInstance1);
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
    if (!CreateAndUpdateETSNewMultiDimArrayInstanceExpression(context)) {
        return TEST_ERROR_CODE;
    }
    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);
    if (!CreateAndUpdateETSLaunchExpression(context)) {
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