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
 *    es2panda_FunctionSignature *(*CreateFunctionSignature)(es2panda_Context *context, es2panda_AstNode *typeParams,
 *                                                           es2panda_AstNode **params, size_t paramsLen,
 *                                                           es2panda_AstNode *returnTypeAnnotation, bool hasReceiver);
 *    es2panda_AstNode **(*FunctionSignatureParamsConst)(es2panda_Context *context,
 *                                                       es2panda_FunctionSignature *classInstance,
 *                                                       size_t *returnTypeLen);
 *    es2panda_AstNode **(*FunctionSignatureParams)(es2panda_Context *context,
 *                                                  es2panda_FunctionSignature *classInstance,size_t *returnTypeLen);
 *    es2panda_AstNode *(*FunctionSignatureTypeParams)(es2panda_Context *context,
 *                                                     es2panda_FunctionSignature *classInstance);
 *    const es2panda_AstNode *(*FunctionSignatureTypeParamsConst)(es2panda_Context *context,
 *                                                                es2panda_FunctionSignature *classInstance);
 *    es2panda_AstNode *(*FunctionSignatureReturnType)(es2panda_Context *context,
 *                                                     es2panda_FunctionSignature *classInstance);
 *    void (*FunctionSignatureSetReturnType)(es2panda_Context *context, es2panda_FunctionSignature *classInstance,
 *                                           es2panda_AstNode *type);
 *    const es2panda_AstNode *(*FunctionSignatureReturnTypeConst)(es2panda_Context *context,
 *                                                                es2panda_FunctionSignature *classInstance);
 *    void (*FunctionSignatureIterateConst)(es2panda_Context *context, es2panda_FunctionSignature *classInstance,
 *                                          NodeTraverser cb);
 *    es2panda_FunctionSignature *(*FunctionSignatureClone)(es2panda_Context *context,
 *                                                          es2panda_FunctionSignature *classInstance);
 *    bool (*FunctionSignatureHasReceiverConst)(es2panda_Context *context, es2panda_FunctionSignature *classInstance);
 *    bool (*IsDecorator)(es2panda_AstNode *ast);
 *    es2panda_AstNode **(*ClassElementDecoratorsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                      size_t *returnTypeLen);
 *    void (*ClassElementAddDecorator)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                     es2panda_AstNode *decorator);
 *    es2panda_AstNode *(*CreateDecorator)(es2panda_Context *context, es2panda_AstNode *expr);
 *    es2panda_AstNode *(*UpdateDecorator)(es2panda_Context *context, es2panda_AstNode *original,
 *                                         es2panda_AstNode *expr);
 *    const es2panda_AstNode *(*DecoratorExprConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *
 **/

static es2panda_Impl *impl = nullptr;
static es2panda_Context *ctx = nullptr;
static es2panda_AstNode *decoratorNode = nullptr;

static auto source = std::string(R"(
     class ETSGLOBAL {
         static myScriptFunction(param1: string, param2: number): void {
             console.log(param1 + param2);
         }
     }
 )");

static es2panda_AstNode *mainScriptFunc = nullptr;

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!impl->IsMethodDefinition(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }

    auto scriptFunc = impl->MethodDefinitionFunction(ctx, ast);
    if (scriptFunc == nullptr ||
        std::string("myScriptFunction") != impl->IdentifierName(ctx, impl->ScriptFunctionId(ctx, scriptFunc))) {
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    mainScriptFunc = scriptFunc;
}
static void PrintFunctionSignatureParamsConst(es2panda_Context *context, es2panda_FunctionSignature *signature)
{
    size_t paramsLen = 0;
    es2panda_AstNode **params = impl->FunctionSignatureParamsConst(context, signature, &paramsLen);
    if (params != nullptr) {
        for (size_t i = 0; i < paramsLen; i++) {
            std::cout << i << impl->AstNodeDumpJSONConst(context, params[i]) << std::endl;
        }
    }
}

static void PrintFunctionSignatureParams(es2panda_Context *context, es2panda_FunctionSignature *signature)
{
    size_t paramsLen = 0;
    es2panda_AstNode **params1 = impl->FunctionSignatureParams(context, signature, &paramsLen);
    if (params1 != nullptr) {
        for (size_t i = 0; i < paramsLen; i++) {
            std::cout << i << impl->AstNodeDumpJSONConst(context, params1[i]) << std::endl;
        }
    }
}

static void PrintFunctionSignatureTypeParams(es2panda_Context *context, es2panda_FunctionSignature *signature)
{
    es2panda_AstNode *typeParams = impl->FunctionSignatureTypeParams(context, signature);
    if (typeParams != nullptr)
        std::cout << impl->AstNodeDumpJSONConst(context, typeParams) << std::endl;
}

static void PrintFunctionSignatureReturnType(es2panda_Context *context, es2panda_FunctionSignature *signature)
{
    es2panda_AstNode *returnType1 = impl->FunctionSignatureReturnType(context, signature);
    if (returnType1 != nullptr) {
        std::cout << impl->AstNodeDumpJSONConst(context, returnType1) << std::endl;
    }
}

static void PrintFunctionSignatureReturnTypeConst(es2panda_Context *context, es2panda_FunctionSignature *signature)
{
    const es2panda_AstNode *returnType = impl->FunctionSignatureReturnTypeConst(context, signature);
    es2panda_AstNode *nonConstreturnType = const_cast<es2panda_AstNode *>(returnType);
    if (returnType != nullptr) {
        std::cout << impl->AstNodeDumpJSONConst(context, nonConstreturnType) << std::endl;
    }
}

static void PrintFunctionSignatureHasReceiver(es2panda_Context *context, es2panda_FunctionSignature *signature)
{
    bool hasReceiver = impl->FunctionSignatureHasReceiverConst(context, signature);
    std::cout << hasReceiver << std::endl;
}

static bool TestFunctionSignatureApi(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindMainDef);

    es2panda_AstNode *returnTypeAnnotation = nullptr;
    es2panda_AstNode *paramType1 = impl->CreateIdentifier1(context, const_cast<char *>("string"));
    es2panda_AstNode *paramType2 = impl->CreateIdentifier1(context, const_cast<char *>("number"));

    es2panda_AstNode *paramList[2] = {paramType1, paramType2};
    es2panda_FunctionSignature *signature =
        impl->CreateFunctionSignature(context, nullptr, paramList, 2, returnTypeAnnotation, false);

    PrintFunctionSignatureParamsConst(context, signature);
    PrintFunctionSignatureParams(context, signature);
    PrintFunctionSignatureTypeParams(context, signature);
    PrintFunctionSignatureReturnType(context, signature);
    PrintFunctionSignatureReturnTypeConst(context, signature);
    PrintFunctionSignatureHasReceiver(context, signature);

    es2panda_AstNode *returnType1 = impl->CreateIdentifier1(context, const_cast<char *>("void"));
    impl->FunctionSignatureSetReturnType(context, signature, returnType1);
    std::cout << impl->AstNodeDumpJSONConst(context, returnType1) << std::endl;

    impl->FunctionSignatureIterateConst(context, signature, FindMainDef);

    es2panda_FunctionSignature *cloneSignature = impl->FunctionSignatureClone(context, signature);
    if (cloneSignature != nullptr) {
        std::cout << cloneSignature << std::endl;
    }
    return true;
}

bool TestCreateDecorator(es2panda_Context *context)
{
    es2panda_AstNode *decoratorExpr = impl->CreateIdentifier1(context, const_cast<char *>("exampleDecorator"));

    decoratorNode = impl->CreateDecorator(context, decoratorExpr);

    if (decoratorNode == nullptr) {
        return false;
    }

    impl->IsDecorator(decoratorNode);
    bool canHaveDecorator = impl->AstNodeCanHaveDecoratorConst(context, decoratorNode, true);
    std::cout << canHaveDecorator << std::endl;

    std::cout << impl->AstNodeDumpJSONConst(context, decoratorNode) << std::endl;

    es2panda_AstNode *newExpr = impl->CreateIdentifier1(context, const_cast<char *>("newExpr"));
    es2panda_AstNode *updatedDecorator = impl->UpdateDecorator(context, decoratorNode, newExpr);
    if (updatedDecorator != nullptr) {
        std::cout << impl->AstNodeDumpJSONConst(context, updatedDecorator) << std::endl;
    }

    const es2panda_AstNode *expr = impl->DecoratorExprConst(context, decoratorNode);
    if (expr != nullptr) {
        std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(expr)) << std::endl;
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
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);

    if (context == nullptr) {
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!TestFunctionSignatureApi(context)) {
        return TEST_ERROR_CODE;
    }

    if (!TestCreateDecorator(context)) {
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
