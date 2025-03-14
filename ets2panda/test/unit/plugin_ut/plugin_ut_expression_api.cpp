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
#include <cstring>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 *
 *   bool (*IsExpression)(es2panda_AstNode *ast);
 *   bool (*IsBlockExpression)(es2panda_AstNode *ast);
 *   bool (*IsAwaitExpression)(es2panda_AstNode *ast);
 *   bool (*IsArrowFunctionExpression)(es2panda_AstNode *ast);
 *   bool (*IsETSWildcardType)(es2panda_AstNode *ast);
 *   bool (*ExpressionIsGroupedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*ExpressionSetGrouped)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*ExpressionIsErrorExpressionConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*MaybeOptionalExpressionIsOptionalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*MaybeOptionalExpressionClearOptional)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*ExpressionIsBrokenExpressionConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   char *(*ExpressionToStringConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*AnnotatedExpressionTypeAnnotationConst)(es2panda_Context *context,
 *                                                               es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateBlockExpression)(es2panda_Context *context, es2panda_AstNode **statements,
 *                                              size_t statementsLen);
 *   es2panda_AstNode *(*UpdateBlockExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode **statements, size_t statementsLen);
 *   es2panda_AstNode **(*BlockExpressionStatementsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                        size_t *returnTypeLen);
 *   es2panda_AstNode **(*BlockExpressionStatements)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                   size_t *returnTypeLen);
 *   void (*BlockExpressionAddStatements)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                        es2panda_AstNode **statements, size_t statementsLen);
 *   void (*BlockExpressionAddStatement)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                       es2panda_AstNode *statement);
 *   void (*BlockExpressionSetScope)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                   es2panda_Scope *scope);
 *   es2panda_AstNode *(*CreateAwaitExpression)(es2panda_Context *context, es2panda_AstNode *argument);
 *   es2panda_AstNode *(*UpdateAwaitExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *argument);
 *   const es2panda_AstNode *(*AwaitExpressionArgumentConst)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateArrowFunctionExpression)(es2panda_Context *context, es2panda_AstNode *func);
 *   es2panda_AstNode *(*UpdateArrowFunctionExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                      es2panda_AstNode *func);
 *   const es2panda_AstNode *(*ArrowFunctionExpressionFunctionConst)(es2panda_Context *context,
 *                                                                   es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ArrowFunctionExpressionFunction)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*ArrowFunctionExpressionAnnotations)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *   es2panda_AstNode **(*ArrowFunctionExpressionAnnotationsConst)(es2panda_Context *context,
 *                                                                 es2panda_AstNode *classInstance,
 *                                                                 size_t *returnTypeLen);
 *   void (*ArrowFunctionExpressionSetAnnotations)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                 es2panda_AstNode **annotations, size_t annotationsLen);
 *   es2panda_AstNode *(*CreateETSWildcardType)(es2panda_Context *context, es2panda_AstNode *typeReference,
 *                                              Es2pandaModifierFlags flags);
 *   es2panda_AstNode *(*UpdateETSWildcardType)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *typeReference, Es2pandaModifierFlags flags);
 *   es2panda_AstNode *(*ETSWildcardTypeTypeReference)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ETSWildcardTypeTypeReferenceConst)(es2panda_Context *context,
 *                                                                es2panda_AstNode *classInstance);
 *
 */

static es2panda_Impl *impl = nullptr;

static es2panda_AstNode *expr = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

static void FindExpression(es2panda_AstNode *ast)
{
    if (!impl->IsExpression(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindExpression);
        return;
    }
    expr = ast;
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

static bool ExpressionHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindExpression);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || expr == nullptr) {
        return false;
    }
    std::cout << impl->AstNodeDumpJSONConst(context, expr) << std::endl;
    impl->ExpressionSetGrouped(context, expr);
    if (!impl->ExpressionIsGroupedConst(context, expr)) {
        return false;
    }

    if (impl->ExpressionIsLiteralConst(context, expr)) {
        return false;
    }

    if (impl->ExpressionIsBrokenExpressionConst(context, expr)) {
        return false;
    }
    impl->MaybeOptionalExpressionClearOptional(context, expr);
    if (impl->MaybeOptionalExpressionIsOptionalConst(context, expr)) {
        return false;
    }

    char *str = impl->ExpressionToStringConst(context, expr);
    std::cout << str << std::endl;
    es2panda_AstNode *typeAnnotationValue = impl->ArrayExpressionTypeAnnotationConst(context, expr);
    std::cout << impl->AstNodeDumpJSONConst(context, typeAnnotationValue) << std::endl;

    return true;
}

static bool BlockExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *arg1 = impl->CreateStringLiteral1(context, const_cast<char *>("a = 1"));
    es2panda_AstNode *arg2 = impl->CreateStringLiteral1(context, const_cast<char *>("b = 2"));
    es2panda_AstNode *statements[] = {arg1, arg2};
    es2panda_AstNode *blockExpression = impl->CreateBlockExpression(context, statements, 2);
    std::cout << impl->AstNodeDumpJSONConst(context, blockExpression) << std::endl;
    if (!impl->IsBlockExpression(blockExpression)) {
        return false;
    }

    es2panda_AstNode *arg3 = impl->CreateStringLiteral1(context, const_cast<char *>("c = 3"));
    es2panda_AstNode *arg4 = impl->CreateStringLiteral1(context, const_cast<char *>("d = 4"));
    es2panda_AstNode *statements1[] = {arg3, arg4};
    size_t statementsLen = 2;
    impl->BlockExpressionAddStatement(context, blockExpression, arg3);
    std::cout << impl->AstNodeDumpJSONConst(context, blockExpression) << std::endl;
    impl->BlockExpressionAddStatements(context, blockExpression, statements1, statementsLen);
    std::cout << impl->AstNodeDumpJSONConst(context, blockExpression) << std::endl;

    size_t returnTypeLen = 0;
    es2panda_AstNode **statementsValue = impl->BlockExpressionStatements(context, blockExpression, &returnTypeLen);
    std::cout << "Number of statements: " << returnTypeLen << std::endl;
    for (size_t i = 0; i < returnTypeLen; ++i) {
        std::cout << "Statement " << i << ": " << statementsValue[i] << std::endl;
    }
    es2panda_AstNode **statementsValueConst =
        impl->BlockExpressionStatementsConst(context, blockExpression, &returnTypeLen);
    std::cout << "Number of statements: " << returnTypeLen << std::endl;
    for (size_t i = 0; i < returnTypeLen; ++i) {
        std::cout << "Statement " << i << ": " << statementsValueConst[i] << std::endl;
    }
    es2panda_AstNode *arg5 = impl->CreateStringLiteral1(context, const_cast<char *>("e = 5"));
    es2panda_AstNode *arg6 = impl->CreateStringLiteral1(context, const_cast<char *>("f = 6"));
    es2panda_AstNode *statementsUpdate[] = {arg5, arg6};
    size_t statementsLenUpdate = 2;
    es2panda_AstNode *blockExpressionUpdate =
        impl->UpdateBlockExpression(context, blockExpression, statementsUpdate, statementsLenUpdate);
    std::cout << impl->AstNodeDumpJSONConst(context, blockExpressionUpdate) << std::endl;

    es2panda_Scope *scope = impl->AstNodeScopeConst(context, blockExpression);
    impl->BlockExpressionSetScope(context, blockExpression, scope);
    return true;
}

static bool AwaitExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *arg1 = impl->CreateStringLiteral1(context, const_cast<char *>("awaitExpression"));
    es2panda_AstNode *awaitExpression = impl->CreateAwaitExpression(context, arg1);
    std::cout << impl->AstNodeDumpJSONConst(context, awaitExpression) << std::endl;
    if (!impl->IsAwaitExpression(awaitExpression)) {
        return false;
    }

    es2panda_AstNode *arg2 = impl->CreateStringLiteral1(context, const_cast<char *>("updateAwaitExpression"));
    es2panda_AstNode *updateAwaitExpression = impl->UpdateAwaitExpression(context, awaitExpression, arg2);
    std::cout << impl->AstNodeDumpJSONConst(context, updateAwaitExpression) << std::endl;

    const es2panda_AstNode *value = impl->AwaitExpressionArgumentConst(context, updateAwaitExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(value)) << std::endl;
    return true;
}

void GetArrowFunctionExpressionValue(es2panda_Context *context, es2panda_AstNode *arrowFunctionExpression)
{
    es2panda_AstNode *arrowFunc = impl->ArrowFunctionExpressionFunction(context, arrowFunctionExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, arrowFunc) << std::endl;
    const es2panda_AstNode *arrowFuncConst =
        impl->ArrowFunctionExpressionFunctionConst(context, arrowFunctionExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(arrowFuncConst)) << std::endl;
    size_t returnTypeLen = 0;
    es2panda_AstNode **annotation =
        impl->ArrowFunctionExpressionAnnotations(context, arrowFunctionExpression, &returnTypeLen);
    std::cout << "Number of annotation: " << returnTypeLen << std::endl;
    for (size_t i = 0; i < returnTypeLen; ++i) {
        std::cout << "Annotation " << i << ": " << annotation[i] << std::endl;
    }
    es2panda_AstNode **annotationConst =
        impl->ArrowFunctionExpressionAnnotationsConst(context, arrowFunctionExpression, &returnTypeLen);
    std::cout << "Number of annotation: " << returnTypeLen << std::endl;
    for (size_t i = 0; i < returnTypeLen; ++i) {
        std::cout << "Annotation " << i << ": " << annotationConst[i] << std::endl;
    }
}

static bool ArrowFunctionExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *key = impl->CreateIdentifier1(context, const_cast<char *>("arrowFunction"));
    es2panda_AstNode *body = impl->CreateBlockStatement(context, nullptr, 0);
    es2panda_AstNode *scriptFunction = impl->CreateScriptFunction(
        context, body,
        impl->CreateFunctionSignature(context, nullptr, nullptr, 0,
                                      impl->CreateETSPrimitiveType(context, PRIMITIVE_TYPE_VOID), false),
        SCRIPT_FUNCTION_FLAGS_NONE, MODIFIER_FLAGS_NONE);
    impl->AstNodeSetParent(context, body, scriptFunction);
    es2panda_AstNode *ident = impl->CreateIdentifier1(context, const_cast<char *>("arrowFunction1"));
    impl->ScriptFunctionSetIdent(context, scriptFunction, ident);
    impl->AstNodeSetParent(context, ident, scriptFunction);
    es2panda_AstNode *value = impl->CreateFunctionExpression(context, scriptFunction);
    impl->AstNodeSetParent(context, scriptFunction, value);

    es2panda_AstNode *func =
        impl->CreateMethodDefinition(context, METHOD_DEFINITION_KIND_METHOD, key, value, MODIFIER_FLAGS_NONE, false);
    es2panda_AstNode *arrowFunctionExpression = impl->CreateArrowFunctionExpression(context, func);
    std::cout << impl->AstNodeDumpJSONConst(context, arrowFunctionExpression) << std::endl;
    if (!impl->IsArrowFunctionExpression(arrowFunctionExpression)) {
        return false;
    }
    es2panda_AstNode *arg1 = impl->CreateStringLiteral1(context, const_cast<char *>("annotations1"));
    es2panda_AstNode *arg2 = impl->CreateStringLiteral1(context, const_cast<char *>("annotations2"));
    es2panda_AstNode *annotations[] = {arg1, arg2};
    size_t annotationsLen = 2;
    impl->ArrowFunctionExpressionSetAnnotations(context, arrowFunctionExpression, annotations, annotationsLen);
    GetArrowFunctionExpressionValue(context, arrowFunctionExpression);
    es2panda_AstNode *keyUpdate = impl->CreateIdentifier1(context, const_cast<char *>("arrowFunctionUpdate"));
    es2panda_AstNode *funcUpdate = impl->CreateMethodDefinition(context, METHOD_DEFINITION_KIND_METHOD, keyUpdate,
                                                                value, MODIFIER_FLAGS_NONE, true);
    es2panda_AstNode *arrowFunctionExprUpdate =
        impl->UpdateArrowFunctionExpression(context, arrowFunctionExpression, funcUpdate);
    std::cout << impl->AstNodeDumpJSONConst(context, arrowFunctionExprUpdate) << std::endl;
    return true;
}

static bool ETSWildcardTypeHandle(es2panda_Context *context)
{
    es2panda_Type *numberType = impl->CreateNumberType(context);
    es2panda_Type *typeReference = impl->CreateTypeReference(context, &numberType);
    Es2pandaModifierFlags flags = Es2pandaModifierFlags::MODIFIER_FLAGS_IN;
    es2panda_AstNode *wildcardType =
        impl->CreateETSWildcardType(context, reinterpret_cast<es2panda_AstNode *>(typeReference), flags);
    if (!impl->IsETSWildcardType(wildcardType)) {
        return false;
    }
    Es2pandaModifierFlags flagsUpadte = Es2pandaModifierFlags::MODIFIER_FLAGS_OUT;
    es2panda_AstNode *wildcardTypeUpdate = impl->UpdateETSWildcardType(
        context, wildcardType, reinterpret_cast<es2panda_AstNode *>(typeReference), flagsUpadte);

    es2panda_AstNode *typeRef = impl->ETSWildcardTypeTypeReference(context, wildcardTypeUpdate);
    if (typeRef == nullptr) {
        return false;
    }
    const es2panda_AstNode *typeRefConst = impl->ETSWildcardTypeTypeReferenceConst(context, wildcardTypeUpdate);
    if (typeRefConst == nullptr) {
        return false;
    }
    return true;
}

static bool UtTest(es2panda_Context *context)
{
    if (!ExpressionHandle(context)) {
        return false;
    }

    if (!BlockExpressionHandle(context)) {
        return false;
    }

    if (!AwaitExpressionHandle(context)) {
        return false;
    }

    if (!ArrowFunctionExpressionHandle(context)) {
        return false;
    }

    if (!ETSWildcardTypeHandle(context)) {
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
    std::cout << args << std::endl;
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromFile(config, argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!UtTest(context)) {
        std::cerr << "FAILED TO execute on Afterparse BOUND" << std::endl;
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
