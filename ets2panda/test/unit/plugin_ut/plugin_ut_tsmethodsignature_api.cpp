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
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * *Covered C API List:
 *    bool (*IsSpreadElement)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateSpreadElement)(es2panda_Context *context, Es2pandaAstNodeType nodeType,
 *                                             es2panda_AstNode *argument);
 *    es2panda_AstNode *(*UpdateSpreadElement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                             Es2pandaAstNodeType nodeType, es2panda_AstNode *argument);
 *    const es2panda_AstNode *(*SpreadElementArgumentConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*SpreadElementArgument)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*SpreadElementIsOptionalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    es2panda_AstNode **(*SpreadElementDecoratorsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                       size_t *returnTypeLen);
 *    void (*SpreadElementSetOptional)(es2panda_Context *context, es2panda_AstNode *classInstance, bool optional);
 *    es2panda_ValidationInfo *(*SpreadElementValidateExpression)(es2panda_Context *context,
 *                                                                es2panda_AstNode *classInstance);
 *    bool (*SpreadElementConvertibleToRest)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                           bool isDeclaration, bool allowPattern);
 *    es2panda_AstNode *(*SpreadElementTypeAnnotationConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    void (*SpreadElementSetTsTypeAnnotation)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                             es2panda_AstNode *typeAnnotation);
 *    bool (*IsTSMethodSignature)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateTSMethodSignature)(es2panda_Context *context, es2panda_AstNode *key,
 *                                                 es2panda_FunctionSignature *signature, bool computed, bool optional);
 *    es2panda_AstNode *(*UpdateTSMethodSignature)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                 es2panda_AstNode *key, es2panda_FunctionSignature *signature,
 *                                                 bool computed, bool optional);
 *    void (*TSMethodSignatureSetScope)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                      es2panda_Scope *scope);
 *    const es2panda_AstNode *(*TSMethodSignatureKeyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*TSMethodSignatureKey)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    const es2panda_AstNode *(*TSMethodSignatureTypeParamsConst)(es2panda_Context *context,
 *                                                                es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*TSMethodSignatureTypeParams)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    es2panda_AstNode **(*TSMethodSignatureParamsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                       size_t *returnTypeLen);
 *    const es2panda_AstNode *(*TSMethodSignatureReturnTypeAnnotationConst)(es2panda_Context *context,
 *                                                                          es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*TSMethodSignatureReturnTypeAnnotation)(es2panda_Context *context,
 *                                                               es2panda_AstNode *classInstance);
 *    bool (*TSMethodSignatureComputedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*TSMethodSignatureOptionalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *
 **/

static es2panda_Impl *impl = nullptr;

/*
 *    Test the TSMethodSignature API.
 */
static bool TestTSMethodSignatureApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsTSMethodSignature(classInstance)) {
        return false;
    }

    es2panda_Scope *scope = nullptr;
    impl->TSMethodSignatureSetScope(context, classInstance, scope);

    const es2panda_AstNode *keyConst = impl->TSMethodSignatureKeyConst(context, classInstance);
    PointerIsNullReturnFalse(keyConst);

    es2panda_AstNode *key = impl->TSMethodSignatureKey(context, classInstance);
    PointerIsNullReturnFalse(key);

    es2panda_AstNode *typeParams = impl->TSMethodSignatureTypeParams(context, classInstance);
    PointerIsNullReturnFalse(typeParams);

    const es2panda_AstNode *typeParamsConst = impl->TSMethodSignatureTypeParamsConst(context, classInstance);
    PointerIsNullReturnFalse(typeParamsConst);

    size_t paramsLen = 2;
    es2panda_AstNode **params = impl->TSMethodSignatureParamsConst(context, classInstance, &paramsLen);
    PointerIsNullReturnFalse(params);

    const es2panda_AstNode *returnTypeConst = impl->TSMethodSignatureReturnTypeAnnotationConst(context, classInstance);
    PointerIsNullReturnFalse(returnTypeConst);

    es2panda_AstNode *returnType = impl->TSMethodSignatureReturnTypeAnnotation(context, classInstance);
    PointerIsNullReturnFalse(returnType);

    if (impl->TSMethodSignatureComputedConst(context, classInstance)) {
        return false;
    }

    if (impl->TSMethodSignatureOptionalConst(context, classInstance)) {
        return false;
    }

    return true;
}

/*
 *    "methodName:myMethodSignature;returnTypeName:void"
 *    is changed to
 *    "methodName:NewMethodSignature;returnTypeName:int"
 */
static bool CreateAndUpdateTSMethodSignature(es2panda_Context *context)
{
    es2panda_AstNode *typeParams = impl->CreateIdentifier1(context, const_cast<char *>("T"));
    es2panda_AstNode *paramType1 = impl->CreateIdentifier1(context, const_cast<char *>("string"));
    es2panda_AstNode *paramType2 = impl->CreateIdentifier1(context, const_cast<char *>("number"));
    es2panda_AstNode *paramList[2] = {paramType1, paramType2};
    size_t paramsLen = 2;

    std::string methodName = "myMethodSignature";
    auto *memForMethodName = static_cast<char *>(impl->AllocMemory(context, methodName.size() + 1, 1));
    std::copy_n(methodName.c_str(), methodName.size() + 1, memForMethodName);
    es2panda_AstNode *keyNode = impl->CreateIdentifier1(context, memForMethodName);
    PointerIsNullReturnFalse(keyNode);

    std::string returnTypeName = "void";
    auto *memForReturnType = static_cast<char *>(impl->AllocMemory(context, returnTypeName.size() + 1, 1));
    std::copy_n(returnTypeName.c_str(), returnTypeName.size() + 1, memForReturnType);
    es2panda_AstNode *returnTypeAnnotation = impl->CreateIdentifier1(context, memForReturnType);
    PointerIsNullReturnFalse(returnTypeAnnotation);

    es2panda_FunctionSignature *signature =
        impl->CreateFunctionSignature(context, typeParams, paramList, paramsLen, returnTypeAnnotation, false);

    es2panda_AstNode *tsMethodSignature = impl->CreateTSMethodSignature(context, keyNode, signature, false, false);
    PointerIsNullReturnFalse(tsMethodSignature);
    if (!TestTSMethodSignatureApi(context, tsMethodSignature)) {
        return false;
    }

    es2panda_AstNode *newTypeParams = impl->CreateIdentifier1(context, const_cast<char *>("T"));
    es2panda_AstNode *newParamType1 = impl->CreateIdentifier1(context, const_cast<char *>("string"));
    es2panda_AstNode *newParamType2 = impl->CreateIdentifier1(context, const_cast<char *>("number"));
    es2panda_AstNode *newParamList[2] = {newParamType1, newParamType2};
    size_t newParamsLen = 2;

    std::string newMethodName = "NewMethodSignature";
    auto *newMemForMethodName = static_cast<char *>(impl->AllocMemory(context, newMethodName.size() + 1, 1));
    std::copy_n(newMethodName.c_str(), newMethodName.size() + 1, newMemForMethodName);
    es2panda_AstNode *newKeyNode = impl->CreateIdentifier1(context, newMemForMethodName);
    PointerIsNullReturnFalse(newKeyNode);

    std::string returnTypeName1 = "int";
    auto *memForReturnType1 = static_cast<char *>(impl->AllocMemory(context, returnTypeName1.size() + 1, 1));
    std::copy_n(returnTypeName1.c_str(), returnTypeName1.size() + 1, memForReturnType1);
    es2panda_AstNode *returnTypeAnnotation1 = impl->CreateIdentifier1(context, memForReturnType1);
    PointerIsNullReturnFalse(returnTypeAnnotation1);

    es2panda_FunctionSignature *newSignature =
        impl->CreateFunctionSignature(context, newTypeParams, newParamList, newParamsLen, returnTypeAnnotation1, false);
    PointerIsNullReturnFalse(newSignature);

    es2panda_AstNode *newTSMethodSignature =
        impl->UpdateTSMethodSignature(context, tsMethodSignature, newKeyNode, newSignature, false, false);
    PointerIsNullReturnFalse(newTSMethodSignature);
    if (!TestTSMethodSignatureApi(context, newTSMethodSignature)) {
        return false;
    }

    return true;
}

/*
 *    Test the SpreadElement API.
 */
static bool TestSpreadElementApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsSpreadElement(classInstance)) {
        return false;
    }

    const es2panda_AstNode *argumentConst = impl->SpreadElementArgumentConst(context, classInstance);
    PointerIsNullReturnFalse(argumentConst);

    es2panda_AstNode *arguments = impl->SpreadElementArgument(context, classInstance);
    PointerIsNullReturnFalse(arguments);

    if (impl->SpreadElementIsOptionalConst(context, classInstance)) {
        return false;
    }

    size_t decoratorsLen = 2;
    es2panda_AstNode **decorators = impl->SpreadElementDecoratorsConst(context, classInstance, &decoratorsLen);
    PointerIsNullReturnFalse(decorators);

    impl->SpreadElementSetOptional(context, classInstance, false);

    es2panda_ValidationInfo *validationInfo = impl->SpreadElementValidateExpression(context, classInstance);
    PointerIsNullReturnFalse(validationInfo);

    if (!impl->SpreadElementConvertibleToRest(context, classInstance, false, true)) {
        return false;
    }

    es2panda_AstNode *SetTSTypeAnnotation = impl->CreateIdentifier1(context, const_cast<char *>("string"));
    impl->SpreadElementSetTsTypeAnnotation(context, classInstance, SetTSTypeAnnotation);

    es2panda_AstNode *typeAnnotation = impl->SpreadElementTypeAnnotationConst(context, classInstance);
    PointerIsNullReturnFalse(typeAnnotation);

    return true;
}

/*
 *    "argName:myArgument"
 *    is changed to
 *    "newargName:NewArgument"
 */
static bool CreateAndUpdateSpreadElement(es2panda_Context *context)
{
    std::string argName = "myArgument";
    Es2pandaAstNodeType nodeType = AST_NODE_TYPE_SPREAD_ELEMENT;
    auto *memForArg = static_cast<char *>(impl->AllocMemory(context, argName.size() + 1, 1));
    std::copy_n(argName.c_str(), argName.size() + 1, memForArg);
    es2panda_AstNode *argument = impl->CreateIdentifier1(context, memForArg);
    es2panda_AstNode *spreadElement = impl->CreateSpreadElement(context, nodeType, argument);
    PointerIsNullReturnFalse(spreadElement);

    if (!TestSpreadElementApi(context, spreadElement)) {
        return false;
    }

    std::string newargName = "NewArgument";
    Es2pandaAstNodeType nodeType1 = AST_NODE_TYPE_SPREAD_ELEMENT;
    auto *newmemForArg = static_cast<char *>(impl->AllocMemory(context, newargName.size() + 1, 1));
    std::copy_n(newargName.c_str(), newargName.size() + 1, newmemForArg);
    es2panda_AstNode *newargument = impl->CreateIdentifier1(context, newmemForArg);
    PointerIsNullReturnFalse(newargument);

    es2panda_AstNode *newspreadElement = impl->UpdateSpreadElement(context, spreadElement, nodeType1, newargument);
    PointerIsNullReturnFalse(newspreadElement);

    if (!TestSpreadElementApi(context, newspreadElement)) {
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
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromFile(config, argv[argc - 1]);
    if (context == nullptr) {
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);
    if (!CreateAndUpdateTSMethodSignature(context)) {
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);
    if (!CreateAndUpdateSpreadElement(context)) {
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
