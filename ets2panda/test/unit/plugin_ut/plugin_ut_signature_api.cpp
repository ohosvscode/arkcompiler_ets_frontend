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
 *    bool (*IsTSPropertySignature)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateTSPropertySignature)(es2panda_Context *context, es2panda_AstNode *key,
 *                                                   es2panda_AstNode *typeAnnotation, bool computed,
 *                                                   bool optional, bool readonly);
 *    es2panda_AstNode *(*UpdateTSPropertySignature)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                   es2panda_AstNode *key, es2panda_AstNode *typeAnnotation,
 *                                                   bool computed, bool optional, bool readonly);
 *    const es2panda_AstNode *(*TSPropertySignatureKeyConst)(es2panda_Context *context,es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*TSPropertySignatureKey)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*TSPropertySignatureComputedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*TSPropertySignatureOptionalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*TSPropertySignatureReadonlyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*IsTSSignatureDeclaration)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateTSSignatureDeclaration)(es2panda_Context *context,
 *                                                      Es2pandaTSSignatureDeclarationKind kind,
 *                                                      es2panda_FunctionSignature *signature);
 *    es2panda_AstNode *(*UpdateTSSignatureDeclaration)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                      Es2pandaTSSignatureDeclarationKind kind,
 *                                                      es2panda_FunctionSignature *signature);
 *    void (*TSSignatureDeclarationSetScope)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                           es2panda_Scope *scope);
 *    const es2panda_AstNode *(*TSSignatureDeclarationTypeParamsConst)(es2panda_Context *context,
 *                                                                     es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*TSSignatureDeclarationTypeParams)(es2panda_Context *context,
 *                                                          es2panda_AstNode *classInstance);
 *    es2panda_AstNode **(*TSSignatureDeclarationParamsConst)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance,size_t *returnTypeLen);
 *    const es2panda_AstNode *(*TSSignatureDeclarationReturnTypeAnnotationConst)(es2panda_Context *context,
 *                                                                               es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*TSSignatureDeclarationReturnTypeAnnotation)(es2panda_Context *context,
 *                                                                    es2panda_AstNode *classInstance);
 *    Es2pandaTSSignatureDeclarationKind (*TSSignatureDeclarationKindConst)(es2panda_Context *context,
 *                                                                          es2panda_AstNode *classInstance);
 *
 **/

static es2panda_Impl *impl = nullptr;

/*
 *    Test the TSPropertySignature API.
 */
static bool TestTSPropertySignatureApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsTSPropertySignature(classInstance)) {
        return false;
    }

    const es2panda_AstNode *keyConst = impl->TSPropertySignatureKeyConst(context, classInstance);
    PointerIsNullReturnFalse(keyConst);

    es2panda_AstNode *key = impl->TSPropertySignatureKey(context, classInstance);
    PointerIsNullReturnFalse(key);

    if (impl->TSPropertySignatureComputedConst(context, classInstance)) {
        return false;
    }

    if (impl->TSPropertySignatureOptionalConst(context, classInstance)) {
        return false;
    }
    if (impl->TSPropertySignatureReadonlyConst(context, classInstance)) {
        return false;
    }

    es2panda_AstNode *typeAnnotation = impl->TSPropertySignatureTypeAnnotationConst(context, classInstance);
    PointerIsNullReturnFalse(typeAnnotation);

    return true;
}

/*
 *    "TSPropertySignature myPropertyKey: MyTypeAnnotation "
 *    is changed to
 *    "TSPropertySignature newPropertyKey: NewMyTypeAnnotation "
 */
static bool CreateAndUpdateTSPropertySignature(es2panda_Context *context)
{
    es2panda_AstNode *keyNode = impl->CreateIdentifier1(context, const_cast<char *>("myPropertyKey"));
    es2panda_AstNode *typeAnnotationNode = impl->CreateIdentifier1(context, const_cast<char *>("MyTypeAnnotation"));
    bool computed = false;
    bool optional = false;
    bool readonly = false;
    es2panda_AstNode *tsPropertySignatureNode =
        impl->CreateTSPropertySignature(context, keyNode, typeAnnotationNode, computed, optional, readonly);
    PointerIsNullReturnFalse(tsPropertySignatureNode);

    if (!TestTSPropertySignatureApi(context, tsPropertySignatureNode)) {
        return false;
    }

    es2panda_AstNode *newKeyNode = impl->CreateIdentifier1(context, const_cast<char *>("newPropertyKey"));
    es2panda_AstNode *newTypeAnnotationNode =
        impl->CreateIdentifier1(context, const_cast<char *>("NewMyTypeAnnotation"));
    bool newComputed = false;
    bool newOptional = false;
    bool newReadonly = false;
    es2panda_AstNode *updatedTsPropertySignatureNode = impl->UpdateTSPropertySignature(
        context, tsPropertySignatureNode, newKeyNode, newTypeAnnotationNode, newComputed, newOptional, newReadonly);
    PointerIsNullReturnFalse(updatedTsPropertySignatureNode);

    if (!TestTSPropertySignatureApi(context, updatedTsPropertySignatureNode)) {
        return false;
    }

    return true;
}

/*
 *    Test the TSSignatureDeclaration API.
 */
static bool TestTSSignatureDeclarationApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsTSSignatureDeclaration(classInstance)) {
        return false;
    }

    const es2panda_AstNode *typeParamsConst = impl->TSSignatureDeclarationTypeParamsConst(context, classInstance);
    PointerIsNullReturnFalse(typeParamsConst);

    es2panda_AstNode *typeParams = impl->TSSignatureDeclarationTypeParams(context, classInstance);
    PointerIsNullReturnFalse(typeParams);

    size_t paramsLen = 2;
    es2panda_AstNode **params = impl->TSSignatureDeclarationParamsConst(context, classInstance, &paramsLen);
    PointerIsNullReturnFalse(params);

    const es2panda_AstNode *returnTypeConst =
        impl->TSSignatureDeclarationReturnTypeAnnotationConst(context, classInstance);
    PointerIsNullReturnFalse(returnTypeConst);

    es2panda_AstNode *returnType = impl->TSSignatureDeclarationReturnTypeAnnotation(context, classInstance);
    PointerIsNullReturnFalse(returnType);

    Es2pandaTSSignatureDeclarationKind kind = impl->TSSignatureDeclarationKindConst(context, classInstance);
    std::cout << kind << std::endl;

    return true;
}

/*
 *    "TSSignatureDeclaration kind: callSignature; typeParams: []; params: []; returnType: void;"
 *    is changed to
 *    "TSSignatureDeclaration kind: callSignature; typeParams: []; params: []; returnType: int;"
 */
static bool CreateAndUpdateTSSignatureDeclaration(es2panda_Context *context)
{
    Es2pandaTSSignatureDeclarationKind kind = TS_SIGNATURE_DECLARATION_KIND_CALL_SIGNATURE;
    es2panda_AstNode *typeParams = nullptr;
    es2panda_AstNode **params = nullptr;
    size_t paramsLen = 0;

    std::string returnTypeName = "void";
    auto *memForReturnType = static_cast<char *>(impl->AllocMemory(context, returnTypeName.size() + 1, 1));
    std::copy_n(returnTypeName.c_str(), returnTypeName.size() + 1, memForReturnType);
    es2panda_AstNode *returnTypeAnnotation = impl->CreateIdentifier1(context, memForReturnType);
    PointerIsNullReturnFalse(returnTypeAnnotation);

    es2panda_FunctionSignature *signature =
        impl->CreateFunctionSignature(context, typeParams, params, paramsLen, returnTypeAnnotation, false);
    es2panda_AstNode *tsSignatureNode = impl->CreateTSSignatureDeclaration(context, kind, signature);
    PointerIsNullReturnFalse(tsSignatureNode);

    if (!TestTSSignatureDeclarationApi(context, tsSignatureNode)) {
        return false;
    }

    std::string newreturnTypeName = "int";
    auto *newmemForReturnType = static_cast<char *>(impl->AllocMemory(context, newreturnTypeName.size() + 1, 1));
    std::copy_n(newreturnTypeName.c_str(), newreturnTypeName.size() + 1, newmemForReturnType);
    es2panda_AstNode *newreturnTypeAnnotation = impl->CreateIdentifier1(context, newmemForReturnType);
    PointerIsNullReturnFalse(newreturnTypeAnnotation);

    es2panda_FunctionSignature *newsignature =
        impl->CreateFunctionSignature(context, typeParams, params, paramsLen, newreturnTypeAnnotation, false);
    es2panda_AstNode *upSignatureNode =
        impl->UpdateTSSignatureDeclaration(context, tsSignatureNode, kind, newsignature);
    PointerIsNullReturnFalse(upSignatureNode);

    if (!TestTSSignatureDeclarationApi(context, upSignatureNode)) {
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
    if (!CreateAndUpdateTSPropertySignature(context)) {
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);
    if (!CreateAndUpdateTSSignatureDeclaration(context)) {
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