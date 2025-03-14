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
 *    bool (*IsETSFunctionType)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateETSFunctionTypeIr)(es2panda_Context *context, es2panda_FunctionSignature *signature,
 *                                                 Es2pandaScriptFunctionFlags funcFlags);
 *    es2panda_AstNode *(*UpdateETSFunctionTypeIr)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                 es2panda_FunctionSignature *signature,
 *                                                 Es2pandaScriptFunctionFlags funcFlags);
 *    void (*ETSFunctionTypeIrSetScope)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                      es2panda_Scope *scope);
 *    const es2panda_AstNode *(*ETSFunctionTypeIrTypeParamsConst)(es2panda_Context *context,
 *                                                                es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*ETSFunctionTypeIrTypeParams)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    es2panda_AstNode **(*ETSFunctionTypeIrParamsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                       size_t *returnTypeLen);
 *    const es2panda_AstNode *(*ETSFunctionTypeIrReturnTypeConst)(es2panda_Context *context,
 *                                                                es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*ETSFunctionTypeIrReturnType)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*ETSFunctionTypeIrFunctionalInterface)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *    const es2panda_AstNode *(*ETSFunctionTypeIrFunctionalInterfaceConst)(es2panda_Context *context,
 *                                                                         es2panda_AstNode *classInstance);
 *    void (*ETSFunctionTypeIrSetFunctionalInterface)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                    es2panda_AstNode *functionalInterface);
 *    Es2pandaScriptFunctionFlags (*ETSFunctionTypeIrFlags)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*ETSFunctionTypeIrIsThrowingConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*ETSFunctionTypeIrIsRethrowingConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*ETSFunctionTypeIrIsExtensionFunctionConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*IsTSIndexSignature)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateTSIndexSignature)(es2panda_Context *context, es2panda_AstNode *param,
 *                                                es2panda_AstNode *typeAnnotation, bool readonly);
 *    es2panda_AstNode *(*UpdateTSIndexSignature)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                es2panda_AstNode *param, es2panda_AstNode *typeAnnotation,
 *                                                bool readonly);
 *    const es2panda_AstNode *(*TSIndexSignatureParamConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    const es2panda_AstNode *(*TSIndexSignatureTypeAnnotationConst)(es2panda_Context *context,
 *                                                                   es2panda_AstNode *classInstance);
 *    bool (*TSIndexSignatureReadonlyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    Es2pandaTSIndexSignatureKind (*TSIndexSignatureKindConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *
 **/

static es2panda_Impl *impl = nullptr;

static void PrintAstNode(es2panda_Context *context, const es2panda_AstNode *node)
{
    es2panda_AstNode *nonConstNode = const_cast<es2panda_AstNode *>(node);
    std::cout << impl->AstNodeDumpJSONConst(context, nonConstNode) << std::endl;
}

static bool CheckSetETSFunctionTypeIrApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    es2panda_Scope *scope = nullptr;
    impl->ETSFunctionTypeIrSetScope(context, classInstance, scope);

    es2panda_AstNode *functionalInterface = impl->CreateIdentifier1(context, const_cast<char *>("myInterface"));
    impl->ETSFunctionTypeIrSetFunctionalInterface(context, classInstance, functionalInterface);
    return true;
}

static bool TestETSFunctionTypeIrApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsETSFunctionType(classInstance))
        return false;

    const es2panda_AstNode *returnType = impl->ETSFunctionTypeIrReturnType(context, classInstance);
    if (!returnType) {
        return false;
    }
    PrintAstNode(context, returnType);

    size_t paramCount = 0;
    es2panda_AstNode **params = impl->ETSFunctionTypeIrParamsConst(context, classInstance, &paramCount);
    if (!params) {
        return false;
    }
    for (size_t i = 0; i < paramCount; ++i) {
        PrintAstNode(context, params[i]);
    }

    const es2panda_AstNode *functionalInterface = impl->ETSFunctionTypeIrFunctionalInterface(context, classInstance);
    if (!functionalInterface) {
        return false;
    }
    PrintAstNode(context, functionalInterface);

    Es2pandaScriptFunctionFlags flags = impl->ETSFunctionTypeIrFlags(context, classInstance);
    std::cout << flags << std::endl;
    bool isThrowing = impl->ETSFunctionTypeIrIsThrowingConst(context, classInstance);
    std::cout << isThrowing << std::endl;
    bool isReThrowing = impl->ETSFunctionTypeIrIsRethrowingConst(context, classInstance);
    std::cout << isReThrowing << std::endl;
    bool isAsync = impl->ETSFunctionTypeIrIsExtensionFunctionConst(context, classInstance);
    std::cout << isAsync << std::endl;

    const es2panda_AstNode *typeParams = impl->ETSFunctionTypeIrTypeParams(context, classInstance);
    if (!typeParams) {
        return false;
    }
    PrintAstNode(context, typeParams);

    return true;
}

/*
 *    "returnTypeAnnotation:char, paramList:string, number, flags:SCRIPT_FUNCTION_FLAGS_ASYNC"
 *    is changed to
 *    "returnTypeAnnotation:number, paramList:boolean, object, flags:SCRIPT_FUNCTION_FLAGS_NONE"
 */
static bool CreateAndUpdateETSFunctionTypeIr(es2panda_Context *context)
{
    es2panda_AstNode *returnTypeAnnotation = impl->CreateIdentifier1(context, const_cast<char *>("char"));
    es2panda_AstNode *paramType1 = impl->CreateIdentifier1(context, const_cast<char *>("string"));
    es2panda_AstNode *paramType2 = impl->CreateIdentifier1(context, const_cast<char *>("number"));
    es2panda_AstNode *paramList[2] = {paramType1, paramType2};
    es2panda_FunctionSignature *signature =
        impl->CreateFunctionSignature(context, nullptr, paramList, 2, returnTypeAnnotation, false);
    if (!signature) {
        return false;
    }

    Es2pandaScriptFunctionFlags funcFlags = SCRIPT_FUNCTION_FLAGS_ASYNC;
    es2panda_AstNode *node = impl->CreateETSFunctionTypeIr(context, signature, funcFlags);
    if (!node) {
        return false;
    }
    CheckSetETSFunctionTypeIrApi(context, node);
    TestETSFunctionTypeIrApi(context, node);

    es2panda_AstNode *newReturnTypeAnnotation = impl->CreateIdentifier1(context, const_cast<char *>("number"));
    es2panda_AstNode *newParamType1 = impl->CreateIdentifier1(context, const_cast<char *>("boolean"));
    es2panda_AstNode *newParamType2 = impl->CreateIdentifier1(context, const_cast<char *>("object"));
    es2panda_AstNode *newParamList[2] = {newParamType1, newParamType2};
    es2panda_FunctionSignature *newSignature =
        impl->CreateFunctionSignature(context, nullptr, newParamList, 2, newReturnTypeAnnotation, false);
    if (!newSignature) {
        return false;
    }

    Es2pandaScriptFunctionFlags newFuncFlags = SCRIPT_FUNCTION_FLAGS_NONE;
    es2panda_AstNode *newNode = impl->UpdateETSFunctionTypeIr(context, node, newSignature, newFuncFlags);
    if (!newNode) {
        return false;
    }
    CheckSetETSFunctionTypeIrApi(context, node);
    TestETSFunctionTypeIrApi(context, newNode);

    return true;
}

static bool TestETSFunctionTypeIr(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsTSIndexSignature(classInstance)) {
        return false;
    }

    const es2panda_AstNode *paramConst = impl->TSIndexSignatureParamConst(context, classInstance);
    if (!paramConst) {
        return false;
    }
    PrintAstNode(context, paramConst);

    const es2panda_AstNode *typeAnnotationConst = impl->TSIndexSignatureTypeAnnotationConst(context, classInstance);
    if (!typeAnnotationConst) {
        return false;
    }
    PrintAstNode(context, typeAnnotationConst);

    bool isReadonly = impl->TSIndexSignatureReadonlyConst(context, classInstance);
    std::cout << isReadonly << std::endl;

    return true;
}

/*
*    "param:index, typeAnnotation:number, readonly:true"
*    is changed to
*    "param:newIndex, typeAnnotation:string, readonly:false"
*/
static bool CreateAndUpdateTSIndexSignature(es2panda_Context *context)
{
    es2panda_AstNode *param = impl->CreateIdentifier1(context, const_cast<char *>("index"));
    es2panda_AstNode *typeAnnotation = impl->CreateIdentifier1(context, const_cast<char *>("number"));
    bool readonly = true;

    es2panda_AstNode *node = impl->CreateTSIndexSignature(context, param, typeAnnotation, readonly);
    if (!node) {
        return false;
    }
    PrintAstNode(context, node);
    TestETSFunctionTypeIr(context, node);

    es2panda_AstNode *newParam = impl->CreateIdentifier1(context, const_cast<char *>("newIndex"));
    es2panda_AstNode *newTypeAnnotation = impl->CreateIdentifier1(context, const_cast<char *>("string"));
    bool newReadonly = false;

    es2panda_AstNode *newNode = impl->UpdateTSIndexSignature(context, node, newParam, newTypeAnnotation, newReadonly);
    if (!newNode) {
        return false;
    }
    PrintAstNode(context, newNode);
    TestETSFunctionTypeIr(context, newNode);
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
    if (!CreateAndUpdateETSFunctionTypeIr(context)) {
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);
    if (!CreateAndUpdateTSIndexSignature(context)) {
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