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
#include <cstring>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 *    bool (*IsETSParameterExpression)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateETSParameterExpression)(es2panda_Context *context, es2panda_AstNode *identOrSpread,
 *                                                      es2panda_AstNode *initializer);
 *    es2panda_AstNode *(*UpdateETSParameterExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                      es2panda_AstNode *identOrSpread, es2panda_AstNode *initializer);
 *    const es2panda_AstNode *(*ETSParameterExpressionIdentConst)(es2panda_Context *context,
 *                                                                es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*ETSParameterExpressionIdent)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    const es2panda_AstNode *(*ETSParameterExpressionRestParameterConst)(es2panda_Context *context,
 *                                                                        es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*ETSParameterExpressionRestParameter)(es2panda_Context *context,
 *                                                             es2panda_AstNode *classInstance);
 *    const es2panda_AstNode *(*ETSParameterExpressionInitializerConst)(es2panda_Context *context,
 *                                                                      es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*ETSParameterExpressionInitializer)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *    void (*ETSParameterExpressionSetLexerSaved)(es2panda_Context *context, es2panda_AstNode *classInstance, char *s);
 *    char *(*ETSParameterExpressionLexerSavedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    es2panda_Variable *(*ETSParameterExpressionVariableConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *    void (*ETSParameterExpressionSetVariable)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                              es2panda_Variable *variable);
 *    const es2panda_AstNode *(*ETSParameterExpressionTypeAnnotationConst)(es2panda_Context *context,
 *                                                                         es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*ETSParameterExpressionTypeAnnotation)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *    bool (*ETSParameterExpressionIsRestParameterConst)(es2panda_Context *context,
 *    size_t (*ETSParameterExpressionGetRequiredParamsConst)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *    void (*ETSParameterExpressionSetRequiredParams)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                    size_t value);
 *    void (*ETSParameterExpressionSetInitializer)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                 es2panda_AstNode *initExpr);
 *    es2panda_AstNode *(*CreateETSParameterExpression1)(es2panda_Context *context, es2panda_AstNode *identOrSpread,
 *                                                       es2panda_AstNode *initializer);
 *     es2panda_AstNode *(*UpdateETSParameterExpression1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                        es2panda_AstNode *identOrSpread,
 *                                                        es2panda_AstNode *initializer);
 *    const char *(*ETSParameterExpressionNameConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    void (*ETSParameterExpressionSetIdent)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                           es2panda_AstNode *ident);
 *    void (*ETSParameterExpressionSetTypeAnnotation)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                    es2panda_AstNode *typeNode);
 *    bool (*ETSParameterExpressionIsOptionalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    void (*ETSParameterExpressionSetOptional)(es2panda_Context *context, es2panda_AstNode *classInstance, bool value);
 *    es2panda_AstNode **(*ETSParameterExpressionAnnotations)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *    es2panda_AstNode **(*ETSParameterExpressionAnnotationsConst)(es2panda_Context *context,
 *                                                                 es2panda_AstNode *classInstance,
 *                                                                 size_t *returnTypeLen);
 *    void (*ETSParameterExpressionSetAnnotations)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                 es2panda_AstNode **annotations, size_t annotationsLen);
 *
 **/

static es2panda_Impl *impl = nullptr;

static void PrintAstNode(es2panda_Context *context, const es2panda_AstNode *node)
{
    es2panda_AstNode *nonConstNode = const_cast<es2panda_AstNode *>(node);
    std::cout << impl->AstNodeDumpJSONConst(context, nonConstNode) << std::endl;
}

static bool CheckSetETSParameterExpressionApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    es2panda_AstNode *initExpr = impl->CreateNumberLiteral(context, 42);
    impl->ETSParameterExpressionSetInitializer(context, classInstance, initExpr);
    impl->ETSParameterExpressionSetRequiredParams(context, classInstance, 2);
    Es2pandaVariableFlags flags = 0U;
    es2panda_Variable *vars = impl->CreateLocalVariable1(context, flags);
    if (vars) {
        impl->ETSParameterExpressionSetVariable(context, classInstance, vars);
    }
    char *savedStr = strdup("lexer_saved");
    impl->ETSParameterExpressionSetLexerSaved(context, classInstance, savedStr);
    char *savedStrConst = impl->ETSParameterExpressionLexerSavedConst(context, classInstance);
    if (savedStrConst) {
        free(savedStrConst);
    }
    return true;
}

static bool TestETSParameterExpressionApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!impl->IsETSParameterExpression(classInstance)) {
        return false;
    }
    CheckSetETSParameterExpressionApi(context, classInstance);

    const es2panda_AstNode *ident = impl->ETSParameterExpressionIdent(context, classInstance);
    if (ident) {
        PrintAstNode(context, ident);
    }
    const es2panda_AstNode *identConst = impl->ETSParameterExpressionIdentConst(context, classInstance);
    if (identConst) {
        PrintAstNode(context, identConst);
    }
    const es2panda_AstNode *restParam = impl->ETSParameterExpressionRestParameterConst(context, classInstance);
    if (restParam) {
        PrintAstNode(context, restParam);
    }
    es2panda_AstNode *restParam1 = impl->ETSParameterExpressionRestParameter(context, classInstance);
    if (restParam1) {
        PrintAstNode(context, restParam1);
    }
    es2panda_Variable *var = impl->ETSParameterExpressionVariableConst(context, classInstance);
    if (var) {
        std::cout << var << std::endl;
    }
    const es2panda_AstNode *initExpr = impl->ETSParameterExpressionInitializerConst(context, classInstance);
    if (initExpr) {
        PrintAstNode(context, initExpr);
    }
    es2panda_AstNode *initExpr1 = impl->ETSParameterExpressionInitializer(context, classInstance);
    if (initExpr1) {
        PrintAstNode(context, initExpr1);
    }
    const es2panda_AstNode *typeAnnotation = impl->ETSParameterExpressionTypeAnnotationConst(context, classInstance);
    if (typeAnnotation) {
        PrintAstNode(context, typeAnnotation);
    }
    es2panda_AstNode *typeAnnotation1 = impl->ETSParameterExpressionTypeAnnotation(context, classInstance);
    if (typeAnnotation1) {
        PrintAstNode(context, typeAnnotation1);
    }
    bool isRestParameter = impl->ETSParameterExpressionIsRestParameterConst(context, classInstance);
    std::cout << isRestParameter << std::endl;
    size_t requiredParams = impl->ETSParameterExpressionGetRequiredParamsConst(context, classInstance);
    std::cout << requiredParams << std::endl;
    return true;
}

static bool NewAddETSParameterExpressionApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    const char *name = impl->ETSParameterExpressionNameConst(context, classInstance);
    if (!name) {
        return false;
    }
    es2panda_AstNode *ident = impl->CreateIdentifier1(context, const_cast<char *>("ident"));
    impl->ETSParameterExpressionSetIdent(context, classInstance, ident);

    es2panda_AstNode *typeNode = impl->CreateIdentifier1(context, const_cast<char *>("type"));
    impl->ETSParameterExpressionSetTypeAnnotation(context, classInstance, typeNode);

    bool isOptional = true;
    impl->ETSParameterExpressionSetOptional(context, classInstance, isOptional);
    bool isOptional1 = impl->ETSParameterExpressionIsOptionalConst(context, classInstance);
    std::cout << isOptional1 << std::endl;

    es2panda_AstNode **annotations = new es2panda_AstNode *[2];
    annotations[0] = impl->CreateIdentifier1(context, const_cast<char *>("anno1"));
    annotations[1] = impl->CreateIdentifier1(context, const_cast<char *>("anno2"));
    size_t annotationsLen = 2;
    impl->ETSParameterExpressionSetAnnotations(context, classInstance, annotations, annotationsLen);
    PrintAstNode(context, classInstance);
    es2panda_AstNode **Annotations = impl->ETSParameterExpressionAnnotations(context, classInstance, &annotationsLen);
    if (Annotations) {
        for (size_t i = 0; i < annotationsLen; i++) {
            PrintAstNode(context, Annotations[i]);
        }
    }

    es2panda_AstNode **AnnotationsConst =
        impl->ETSParameterExpressionAnnotationsConst(context, classInstance, &annotationsLen);
    if (AnnotationsConst) {
        for (size_t i = 0; i < annotationsLen; i++) {
            PrintAstNode(context, AnnotationsConst[i]);
        }
    }
    return true;
}

/*
 *    "ETSParameterExpression:identOrSpread:param;identOrSpread1:param1;"
 *    is changed to
 *    "ETSParameterExpression:identOrSpread:newparam;identOrSpread1:newparam1"
 */
static bool CreateAndUpdateETSParameterExpression(es2panda_Context *context)
{
    es2panda_AstNode *identOrSpread = impl->CreateIdentifier1(context, const_cast<char *>("param"));
    bool isOptional = true;
    es2panda_AstNode *etsParamExpr = impl->CreateETSParameterExpression(context, identOrSpread, isOptional);
    PrintAstNode(context, etsParamExpr);
    TestETSParameterExpressionApi(context, etsParamExpr);

    es2panda_AstNode *newIdentOrSpread = impl->CreateIdentifier1(context, const_cast<char *>("newparam"));
    bool newIsOptional = true;
    es2panda_AstNode *newETSParamExpr =
        impl->UpdateETSParameterExpression(context, etsParamExpr, newIdentOrSpread, newIsOptional);
    PrintAstNode(context, newETSParamExpr);
    TestETSParameterExpressionApi(context, newETSParamExpr);

    es2panda_AstNode *identOrSpread1 = impl->CreateIdentifier1(context, const_cast<char *>("param1"));
    es2panda_AstNode *initializer = impl->CreateNumberLiteral(context, 42);
    es2panda_AstNode *etsParamExpr1 = impl->CreateETSParameterExpression1(context, identOrSpread1, initializer);
    PrintAstNode(context, etsParamExpr1);
    TestETSParameterExpressionApi(context, etsParamExpr1);

    es2panda_AstNode *newIdentOrSpread1 = impl->CreateIdentifier1(context, const_cast<char *>("newparam1"));
    es2panda_AstNode *newinitializer = impl->CreateNumberLiteral(context, 42);
    es2panda_AstNode *newETSParamExpr1 =
        impl->UpdateETSParameterExpression1(context, etsParamExpr1, newIdentOrSpread1, newinitializer);
    PrintAstNode(context, newETSParamExpr1);
    TestETSParameterExpressionApi(context, newETSParamExpr1);
    NewAddETSParameterExpressionApi(context, newETSParamExpr1);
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
    if (!CreateAndUpdateETSParameterExpression(context)) {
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
