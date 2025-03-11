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
 *   bool (*IsArrayExpression)(es2panda_AstNode *ast);
 *   es2panda_AstNode *(*CreateArrayExpression)(es2panda_Context *context, es2panda_AstNode **elements,
 *                                              size_t elementsLen);
 *   es2panda_AstNode *(*UpdateArrayExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode **elements, size_t elementsLen);
 *   es2panda_AstNode *(*CreateArrayExpression1)(es2panda_Context *context, Es2pandaAstNodeType nodeType,
 *                                               es2panda_AstNode **elements, size_t elementsLen, bool trailingComma);
 *   es2panda_AstNode *(*UpdateArrayExpression1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                               Es2pandaAstNodeType nodeType, es2panda_AstNode **elements,
 *                                               size_t elementsLen, bool trailingComma);
 *   es2panda_AstNode **(*ArrayExpressionElementsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                      size_t *returnTypeLen);
 *   es2panda_AstNode **(*ArrayExpressionElements)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                 size_t *returnTypeLen);
 *   void (*ArrayExpressionSetElements)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                      es2panda_AstNode **elements, size_t elementsLen);
 *   bool (*ArrayExpressionIsDeclarationConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*ArrayExpressionIsOptionalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*ArrayExpressionSetDeclaration)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*ArrayExpressionSetOptional)(es2panda_Context *context, es2panda_AstNode *classInstance, bool optional);
 *   void (*ArrayExpressionSetPreferredType)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                           es2panda_Type *preferredType);
 *   es2panda_Type *(*ArrayExpressionGetPreferredType)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_Type *(*ArrayExpressionGetPreferredTypeConst)(es2panda_Context *context,
 *                                                                es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*ArrayExpressionDecoratorsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                        size_t *returnTypeLen);
 *   bool (*ArrayExpressionConvertibleToArrayPattern)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_ValidationInfo *(*ArrayExpressionValidateExpression)(es2panda_Context *context,
 *                                                                 es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ArrayExpressionTypeAnnotationConst)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *   void (*ArrayExpressionSetTsTypeAnnotation)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                              es2panda_AstNode *typeAnnotation);
 *
 */

static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { [1, 2, 3]; }");

static es2panda_AstNode *arrExpr = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

static void FindArrayExpression(es2panda_AstNode *ast)
{
    if (!impl->IsArrayExpression(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindArrayExpression);
        return;
    }
    arrExpr = ast;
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

void GetArrayExpressionValue(es2panda_Context *context, es2panda_AstNode *arrayExpression)
{
    size_t elementsLen = 0;
    es2panda_AstNode **elements = impl->ArrayExpressionElements(context, arrayExpression, &elementsLen);
    std::cout << "Number of elements: " << elementsLen << std::endl;
    for (size_t i = 0; i < elementsLen; ++i) {
        std::cout << "Element " << i << ": " << elements[i] << std::endl;
    }
    es2panda_AstNode **elements1 = impl->ArrayExpressionElementsConst(context, arrayExpression, &elementsLen);
    std::cout << "Number of elements: " << elementsLen << std::endl;
    for (size_t i = 0; i < elementsLen; ++i) {
        std::cout << "Element " << i << ": " << elements1[i] << std::endl;
    }
    es2panda_Type *typeValue = impl->ArrayExpressionGetPreferredType(context, arrayExpression);
    std::cout << typeValue << std::endl;
    const es2panda_Type *typeValueConst = impl->ArrayExpressionGetPreferredTypeConst(context, arrayExpression);
    std::cout << const_cast<es2panda_Type *>(typeValueConst) << std::endl;

    size_t decoratorsLen = 0;
    es2panda_AstNode **decorators = impl->ArrayExpressionDecoratorsConst(context, arrayExpression, &decoratorsLen);
    std::cout << "Number of decorators: " << decoratorsLen << std::endl;
    for (size_t i = 0; i < decoratorsLen; ++i) {
        std::cout << "Decorator " << i << ": " << decorators[i] << std::endl;
    }
    es2panda_AstNode *typeAnnotation = impl->ArrayExpressionTypeAnnotationConst(context, arrayExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, typeAnnotation) << std::endl;
}

static bool ArrayExpressionHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    ctx = context;
    impl->AstNodeIterateConst(context, Ast, FindArrayExpression);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || arrExpr == nullptr) {
        return false;
    }
    es2panda_AstNode *arg1 = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 4));
    es2panda_AstNode *arg2 = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 5));
    es2panda_AstNode *arg3 = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 6));
    es2panda_AstNode *arguments[] = {arg1, arg2, arg3};
    es2panda_AstNode *arrayExpression = impl->CreateArrayExpression(context, arguments, 3);
    std::cout << impl->AstNodeDumpJSONConst(context, arrayExpression) << std::endl;

    es2panda_AstNode *arg4 = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 8));
    es2panda_AstNode *arg5 = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 9));
    es2panda_AstNode *arguments1[] = {arg4, arg5};
    int32_t argumentsLen = 2;
    impl->ArrayExpressionSetElements(context, arrayExpression, arguments1, argumentsLen);
    impl->ArrayExpressionSetDeclaration(context, arrayExpression);
    impl->ArrayExpressionSetOptional(context, arrayExpression, true);
    es2panda_Type *doubleType1 = impl->CreateDoubleType1(context, 6);
    impl->ArrayExpressionSetPreferredType(context, arrayExpression, doubleType1);
    impl->ArrayExpressionSetTsTypeAnnotation(context, arrayExpression, arg3);
    std::cout << impl->AstNodeDumpJSONConst(context, arrayExpression) << std::endl;
    GetArrayExpressionValue(context, arrayExpression);

    if (!impl->ArrayExpressionIsDeclarationConst(context, arrayExpression) ||
        !impl->ArrayExpressionIsOptionalConst(context, arrayExpression) ||
        impl->ArrayExpressionConvertibleToArrayPattern(context, arrayExpression)) {
        return false;
    }
    impl->ArrayExpressionValidateExpression(context, arrayExpression);

    es2panda_AstNode *arg6 = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 10));
    es2panda_AstNode *arg7 = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 11));
    es2panda_AstNode *arguments2[] = {arg6, arg7};
    es2panda_AstNode *updateArrayExpression = impl->UpdateArrayExpression(context, arrayExpression, arguments2, 2);
    std::cout << impl->AstNodeDumpJSONConst(context, updateArrayExpression) << std::endl;

    Es2pandaAstNodeType nodeType = Es2pandaAstNodeType::AST_NODE_TYPE_DECORATOR;
    es2panda_AstNode *arrayExpression1 = impl->CreateArrayExpression1(context, nodeType, arguments1, 2, true);
    std::cout << impl->AstNodeDumpJSONConst(context, arrayExpression1) << std::endl;
    es2panda_AstNode *updateArrayExpression1 =
        impl->UpdateArrayExpression1(context, arrayExpression1, nodeType, arguments2, 2, false);
    std::cout << impl->AstNodeDumpJSONConst(context, updateArrayExpression1) << std::endl;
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

    if (!ArrayExpressionHandle(context)) {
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
