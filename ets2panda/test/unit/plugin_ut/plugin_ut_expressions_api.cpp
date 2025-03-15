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
 *
 *   es2panda_AstNode *(*CreateNewExpression)(es2panda_Context *context, es2panda_AstNode *callee,
 *                                            es2panda_AstNode **arguments, size_t argumentsLen);
 *   es2panda_AstNode *(*UpdateNewExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                            es2panda_AstNode *callee, es2panda_AstNode **arguments,
 *                                            size_t argumentsLen);
 *   const es2panda_AstNode *(*NewExpressionCalleeConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*NewExpressionArgumentsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                     size_t *returnTypeLen);
 *   es2panda_AstNode *(*CreateObjectExpression)(es2panda_Context *context, Es2pandaAstNodeType nodeType,
 *                                               es2panda_AstNode **properties, size_t propertiesLen,
 *                                               bool trailingComma);
 *   es2panda_AstNode *(*UpdateObjectExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                               Es2pandaAstNodeType nodeType, es2panda_AstNode **properties,
 *                                               size_t propertiesLen, bool trailingComma);
 *   es2panda_AstNode **(*ObjectExpressionPropertiesConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                         size_t *returnTypeLen);
 *   bool (*ObjectExpressionIsDeclarationConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*ObjectExpressionIsOptionalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*ObjectExpressionSetPreferredType)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                            es2panda_Type *preferredType);
 *   es2panda_Type *(*ObjectExpressionPreferredTypeConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*ObjectExpressionDecoratorsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                         size_t *returnTypeLen);
 *   es2panda_ValidationInfo *(*ObjectExpressionValidateExpression)(es2panda_Context *context,
 *                                                                  es2panda_AstNode *classInstance);
 *   bool (*ObjectExpressionConvertibleToObjectPattern)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*ObjectExpressionSetDeclaration)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*ObjectExpressionSetOptional)(es2panda_Context *context, es2panda_AstNode *classInstance, bool optional);
 *   es2panda_AstNode *ObjectExpressionTypeAnnotationConst(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void ObjectExpressionSetTsTypeAnnotation(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                            es2panda_AstNode *typeAnnotation);
 *   es2panda_AstNode *(*CreateOmittedExpression)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateOmittedExpression)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateSequenceExpression)(es2panda_Context *context, es2panda_AstNode **sequence,
 *                                                 size_t sequenceLen);
 *   es2panda_AstNode *(*UpdateSequenceExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                 es2panda_AstNode **sequence, size_t sequenceLen);
 *   es2panda_AstNode **(*SequenceExpressionSequenceConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                         size_t *returnTypeLen);
 *   es2panda_AstNode **SequenceExpressionSequence(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                 size_t *returnTypeLen);
 *   es2panda_AstNode *(*CreateSuperExpression)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateSuperExpression)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateTaggedTemplateExpression)(es2panda_Context *context, es2panda_AstNode *tag,
 *                                                       es2panda_AstNode *quasi, es2panda_AstNode *typeParams);
 *   es2panda_AstNode *(*UpdateTaggedTemplateExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                       es2panda_AstNode *tag, es2panda_AstNode *quasi,
 *                                                       es2panda_AstNode *typeParams);
 *   const es2panda_AstNode *(*TaggedTemplateExpressionTagConst)(es2panda_Context *context,
 *                                                               es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*TaggedTemplateExpressionQuasiConst)(es2panda_Context *context,
 *                                                                 es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*TaggedTemplateExpressionTypeParamsConst)(es2panda_Context *context,
 *                                                                      es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateTemplateLiteral)(es2panda_Context *context, es2panda_AstNode **quasis, size_t quasisLen,
 *                                              es2panda_AstNode **expressions, size_t expressionsLen,
 *                                              char *multilineString);
 *   es2panda_AstNode *(*UpdateTemplateLiteral)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode **quasis, size_t quasisLen,
 *                                              es2panda_AstNode **expressions, size_t expressionsLen);
 *   es2panda_AstNode **(*TemplateLiteralQuasisConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                    size_t *returnTypeLen);
 *   es2panda_AstNode **(*TemplateLiteralExpressionsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                         size_t *returnTypeLen);
 *   char *TemplateLiteralGetMultilineStringConst(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateTypeofExpression)(es2panda_Context *context, es2panda_AstNode *argument);
 *   es2panda_AstNode *(*UpdateTypeofExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *argument);
 *   es2panda_AstNode *(*TypeofExpressionArgumentConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateUnaryExpression)(es2panda_Context *context, es2panda_AstNode *argument,
 *                                              Es2pandaTokenType unaryOperator);
 *   es2panda_AstNode *(*UpdateUnaryExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *argument, Es2pandaTokenType unaryOperator);
 *   Es2pandaTokenType (*UnaryExpressionOperatorTypeConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*UnaryExpressionArgument)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*UnaryExpressionArgumentConst)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateUpdateExpression)(es2panda_Context *context, es2panda_AstNode *argument,
 *                                               Es2pandaTokenType updateOperator, bool isPrefix);
 *   es2panda_AstNode *(*UpdateUpdateExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                               es2panda_AstNode *argument, Es2pandaTokenType updateOperator,
 *                                               bool isPrefix);
 *   Es2pandaTokenType (*UpdateExpressionOperatorTypeConst)(es2panda_Context *context,
 *                                                          es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*UpdateExpressionArgument)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*UpdateExpressionArgumentConst)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance);
 *   bool (*UpdateExpressionIsPrefixConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateYieldExpression)(es2panda_Context *context, es2panda_AstNode *argument,
 *                                              bool isDelegate);
 *   es2panda_AstNode *(*UpdateYieldExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *argument, bool isDelegate);
 *   bool (*YieldExpressionHasDelegateConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*YieldExpressionArgumentConst)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *
 */

static es2panda_Impl *impl = nullptr;

static es2panda_AstNode *letStatement = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindLet(es2panda_AstNode *ast)
{
    if (!impl->IsVariableDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindLet);
        return;
    }
    letStatement = ast;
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
        return;
    }
    mainScriptFunc = scriptFunc;
}

/*
 *  Test the NewExpression scene contents
 */
static bool NewExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *year = impl->CreateNumberLiteral1(context, 2024);
    es2panda_AstNode *month = impl->CreateNumberLiteral1(context, 10);
    es2panda_AstNode *day = impl->CreateNumberLiteral1(context, 1);
    es2panda_AstNode *arguments[] = {year, month, day};
    size_t argumentsLen = sizeof(arguments) / sizeof(arguments[0]);
    es2panda_AstNode *newExpression = impl->CreateNewExpression(context, mainScriptFunc, arguments, argumentsLen);
    if (!impl->IsNewExpression(newExpression)) {
        return false;
    }

    es2panda_AstNode *updatedExpression =
        impl->UpdateNewExpression(context, newExpression, mainScriptFunc, arguments, argumentsLen);

    impl->NewExpressionArgumentsConst(context, updatedExpression, &argumentsLen);
    const es2panda_AstNode *finalCallee = impl->NewExpressionCalleeConst(context, updatedExpression);
    PointerIsNullReturnFalse(finalCallee);
    return true;
}

/*
 *  Test the ObjectExpression scene contents
 */
static bool ObjectExpression2Handle(es2panda_Context *context, es2panda_AstNode *updatedObjectExpression)
{
    size_t returnTypeLen = 0;
    impl->ObjectExpressionSetDeclaration(context, updatedObjectExpression);
    auto isDeclaration = impl->ObjectExpressionIsDeclarationConst(context, updatedObjectExpression);
    if (!isDeclaration) {
        return false;
    }
    bool optional = true;
    impl->ObjectExpressionSetOptional(context, updatedObjectExpression, optional);
    auto isOptionalConst = impl->ObjectExpressionIsOptionalConst(context, updatedObjectExpression);
    if (!isOptionalConst) {
        return false;
    }
    es2panda_Type *preferredType = impl->ObjectExpressionPreferredTypeConst(context, updatedObjectExpression);
    impl->ObjectExpressionSetPreferredType(context, updatedObjectExpression, preferredType);
    es2panda_AstNode **decoratorsConst =
        impl->ObjectExpressionDecoratorsConst(context, updatedObjectExpression, &returnTypeLen);
    if (decoratorsConst == nullptr) {
        return false;
    }
    es2panda_ValidationInfo *validateExpression =
        impl->ObjectExpressionValidateExpression(context, updatedObjectExpression);
    if (validateExpression == nullptr) {
        return false;
    }
    auto toObjectPattern = impl->ObjectExpressionConvertibleToObjectPattern(context, updatedObjectExpression);
    if (!toObjectPattern) {
        return false;
    }
    es2panda_AstNode *typeAnnotation = impl->ObjectExpressionTypeAnnotationConst(context, updatedObjectExpression);
    impl->ObjectExpressionSetTsTypeAnnotation(context, updatedObjectExpression, typeAnnotation);
    return true;
}

/*
 *  Test the ObjectExpression scene contents
 */
static bool ObjectExpression1Handle(es2panda_Context *context)
{
    size_t returnTypeLen = 0;
    es2panda_AstNode *key1 = impl->CreateIdentifier1(context, const_cast<char *>("name"));
    es2panda_AstNode *value1 = impl->CreateStringLiteral1(context, const_cast<char *>("Alice"));
    es2panda_AstNode *prop1 = impl->CreateProperty(context, key1, value1);

    es2panda_AstNode *key2 = impl->CreateIdentifier1(context, const_cast<char *>("age"));
    es2panda_AstNode *value2 = impl->CreateNumberLiteral1(context, 30);
    es2panda_AstNode *prop2 = impl->CreateProperty(context, key2, value2);
    es2panda_AstNode *properties[] = {prop1, prop2};
    size_t propertiesLen = sizeof(properties) / sizeof(properties[0]);
    bool trailingComma = false;
    es2panda_AstNode *objectExpression = impl->CreateObjectExpression(
        context, Es2pandaAstNodeType::AST_NODE_TYPE_ANNOTATION_DECLARATION, properties, propertiesLen, trailingComma);

    es2panda_AstNode **propertiesConst =
        impl->ObjectExpressionPropertiesConst(context, objectExpression, &returnTypeLen);
    es2panda_AstNode *updatedObjectExpression = impl->UpdateObjectExpression(
        context, objectExpression, Es2pandaAstNodeType::AST_NODE_TYPE_ANNOTATION_DECLARATION, propertiesConst,
        propertiesLen, trailingComma);
    if (!ObjectExpression2Handle(context, updatedObjectExpression)) {
        return false;
    }
    return true;
}

/*
 *  Test the OmittedExpression scene contents
 */
static bool OmittedExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *omittedExpression = impl->CreateOmittedExpression(context);
    if (!impl->IsOmittedExpression(omittedExpression)) {
        return false;
    }
    es2panda_AstNode *updateExpression = impl->UpdateOmittedExpression(context, omittedExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, updateExpression) << std::endl;
    return true;
}

/*
 *  Test the SequenceExpression scene contents
 */
static bool SequenceExpressionHandle(es2panda_Context *context)
{
    size_t returnTypeLen = 2;
    es2panda_AstNode *expr1 = impl->CreateNumberLiteral1(context, 42);
    es2panda_AstNode *expr2 = impl->CreateIdentifier1(context, const_cast<char *>("value"));
    es2panda_AstNode *sequence[] = {expr1, expr2};
    es2panda_AstNode *sequenceExpression = impl->CreateSequenceExpression(context, sequence, returnTypeLen);
    if (!impl->IsSequenceExpression(sequenceExpression)) {
        return false;
    }

    impl->SequenceExpressionSequence(context, sequenceExpression, &returnTypeLen);
    impl->SequenceExpressionSequenceConst(context, sequenceExpression, &returnTypeLen);
    es2panda_AstNode *updateSequenceExpression =
        impl->UpdateSequenceExpression(context, sequenceExpression, sequence, returnTypeLen);
    std::cout << impl->AstNodeDumpJSONConst(context, updateSequenceExpression) << std::endl;
    return true;
}

/*
 *  Test the SuperExpression scene contents
 */
static bool SuperExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *superExpression = impl->CreateSuperExpression(context);
    if (!impl->IsSuperExpression(superExpression)) {
        return false;
    }
    es2panda_AstNode *updateSuper = impl->UpdateSuperExpression(context, superExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, updateSuper) << std::endl;
    return true;
}

/*
 *  Test the TaggedTemplateExpression scene contents
 */
static bool TaggedTemplateExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *tagFunc = impl->CreateIdentifier1(context, const_cast<char *>("myTag"));
    es2panda_AstNode *quasi1 = impl->CreateStringLiteral1(context, const_cast<char *>("Hello "));
    es2panda_AstNode *quasi2 = impl->CreateStringLiteral1(context, const_cast<char *>("!"));
    es2panda_AstNode *quasis[] = {quasi1, quasi2};
    size_t quasisLen = 2;
    es2panda_AstNode *nameExpr = impl->CreateIdentifier1(context, const_cast<char *>("name"));
    es2panda_AstNode *expressions[] = {nameExpr};
    size_t expressionsLen = 1;
    es2panda_AstNode *quasi = impl->CreateTemplateLiteral(context, quasis, quasisLen, expressions, expressionsLen,
                                                          const_cast<char *>("false"));
    es2panda_AstNode *taggedTemplate = impl->CreateTaggedTemplateExpression(context, tagFunc, quasi, nullptr);

    es2panda_AstNode *updateTaggedTemplate =
        impl->UpdateTaggedTemplateExpression(context, taggedTemplate, tagFunc, quasi, nullptr);
    std::cout << impl->AstNodeDumpJSONConst(context, updateTaggedTemplate) << std::endl;

    const es2panda_AstNode *tag = impl->TaggedTemplateExpressionTagConst(context, taggedTemplate);
    PointerIsNullReturnFalse(tag);
    const es2panda_AstNode *quasiConst = impl->TaggedTemplateExpressionQuasiConst(context, taggedTemplate);
    PointerIsNullReturnFalse(quasiConst);
    const es2panda_AstNode *typeParams = impl->TaggedTemplateExpressionTypeParamsConst(context, taggedTemplate);
    PointerIsNullReturnFalse(typeParams);
    return true;
}

/*
 *  Test the TemplateLiteral scene contents
 */
static bool TemplateLiteralHandle(es2panda_Context *context)
{
    size_t returnTypeLen = 0;
    es2panda_AstNode *quasi1 = impl->CreateStringLiteral1(context, const_cast<char *>("Hello "));
    es2panda_AstNode *quasi2 = impl->CreateStringLiteral1(context, const_cast<char *>(", age: "));
    es2panda_AstNode *quasi3 = impl->CreateStringLiteral1(context, const_cast<char *>("!"));
    es2panda_AstNode *quasis[] = {quasi1, quasi2, quasi3};
    size_t quasisLen = 3;
    es2panda_AstNode *name = impl->CreateIdentifier1(context, const_cast<char *>("name"));
    es2panda_AstNode *age = impl->CreateIdentifier1(context, const_cast<char *>("age"));
    es2panda_AstNode *one = impl->CreateNumberLiteral1(context, 1);
    es2panda_AstNode *agePlusOne =
        impl->CreateBinaryExpression(context, age, one, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS);
    es2panda_AstNode *expressions[] = {name, agePlusOne};
    size_t expressionsLen = 2;
    es2panda_AstNode *templateLiteral = impl->CreateTemplateLiteral(context, quasis, quasisLen, expressions,
                                                                    expressionsLen, const_cast<char *>("false"));
    if (!impl->IsTemplateLiteral(templateLiteral)) {
        return false;
    }
    es2panda_AstNode *updateTemplate = impl->UpdateTemplateLiteral(
        context, templateLiteral, quasis, quasisLen, expressions, expressionsLen, const_cast<char *>("false"));
    PointerIsNullReturnFalse(updateTemplate);
    es2panda_AstNode **tempQuasis = impl->TemplateLiteralQuasisConst(context, templateLiteral, &returnTypeLen);
    PointerIsNullReturnFalse(tempQuasis);
    es2panda_AstNode **tempExpressions =
        impl->TemplateLiteralExpressionsConst(context, templateLiteral, &returnTypeLen);
    PointerIsNullReturnFalse(tempExpressions);
    char *multilineString = impl->TemplateLiteralGetMultilineStringConst(context, templateLiteral);
    if (multilineString == nullptr) {
        return false;
    }
    return true;
}

/*
 *  Test the TypeofExpression scene contents
 */
static bool TypeofExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *typeofExpr = impl->CreateTypeofExpression(context, mainScriptFunc);
    if (!impl->IsTypeofExpression(typeofExpr)) {
        return false;
    }

    es2panda_AstNode *updateTypeof = impl->UpdateTypeofExpression(context, typeofExpr, mainScriptFunc);
    PointerIsNullReturnFalse(updateTypeof);

    es2panda_AstNode *argument = impl->TypeofExpressionArgumentConst(context, typeofExpr);
    PointerIsNullReturnFalse(argument);
    return true;
}

/*
 *  Test the UnaryExpression scene contents
 */
static bool UnaryExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *numberLiteral = impl->CreateNumberLiteral(context, 42);
    es2panda_AstNode *unaryExpr =
        impl->CreateUnaryExpression(context, numberLiteral, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS);
    if (!impl->IsUnaryExpression(unaryExpr)) {
        return false;
    }

    es2panda_AstNode *updateUnary =
        impl->UpdateUnaryExpression(context, unaryExpr, mainScriptFunc, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_MINUS);
    PointerIsNullReturnFalse(updateUnary);

    impl->UnaryExpressionOperatorTypeConst(context, unaryExpr);
    es2panda_AstNode *argument = impl->UnaryExpressionArgument(context, unaryExpr);
    PointerIsNullReturnFalse(argument);
    const es2panda_AstNode *argumentConst = impl->UnaryExpressionArgumentConst(context, unaryExpr);
    PointerIsNullReturnFalse(argumentConst);
    return true;
}

/*
 *  Test the UpdateExpression scene contents
 */
static bool UpdateExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *paramType = impl->CreateIdentifier1(context, const_cast<char *>("i"));
    es2panda_AstNode *createUpdate =
        impl->CreateUpdateExpression(context, paramType, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_PLUS, false);
    if (!impl->IsUpdateExpression(createUpdate)) {
        return false;
    }

    es2panda_AstNode *updateExpression = impl->UpdateUpdateExpression(
        context, createUpdate, paramType, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_PLUS, false);
    PointerIsNullReturnFalse(updateExpression);

    impl->UpdateExpressionOperatorTypeConst(context, createUpdate);
    es2panda_AstNode *argument = impl->UpdateExpressionArgument(context, createUpdate);
    PointerIsNullReturnFalse(argument);

    const es2panda_AstNode *argumentConst = impl->UpdateExpressionArgumentConst(context, createUpdate);
    PointerIsNullReturnFalse(argumentConst);
    if (impl->UpdateExpressionIsPrefixConst(context, createUpdate)) {
        return false;
    }
    return true;
}

/*
 *  Test the YieldExpression scene contents
 */
static bool YieldExpressionHandle(es2panda_Context *context)
{
    es2panda_AstNode *numberLiteral = impl->CreateNumberLiteral(context, 42);
    es2panda_AstNode *yieldExpression = impl->CreateYieldExpression(context, numberLiteral, false);
    if (!impl->IsYieldExpression(yieldExpression)) {
        return false;
    }

    es2panda_AstNode *updateYield = impl->UpdateYieldExpression(context, yieldExpression, numberLiteral, false);
    PointerIsNullReturnFalse(updateYield);

    es2panda_AstNode *yieldExpressionTrue = impl->CreateYieldExpression(context, numberLiteral, true);
    if (!impl->YieldExpressionHasDelegateConst(context, yieldExpressionTrue)) {
        return false;
    }

    const es2panda_AstNode *argumentConst = impl->YieldExpressionArgumentConst(context, yieldExpression);
    PointerIsNullReturnFalse(argumentConst);
    return true;
}

/*
 *  Test the scene entry function
 */
static bool ExpressionEntrance(es2panda_Context *context)
{
    if (!NewExpressionHandle(context)) {
        return false;
    }

    if (!ObjectExpression1Handle(context)) {
        return false;
    }

    if (!OmittedExpressionHandle(context)) {
        return false;
    }

    if (!SequenceExpressionHandle(context)) {
        return false;
    }

    if (!SuperExpressionHandle(context)) {
        return false;
    }

    if (!TaggedTemplateExpressionHandle(context)) {
        return false;
    }

    if (!TemplateLiteralHandle(context)) {
        return false;
    }

    if (!TypeofExpressionHandle(context)) {
        return false;
    }

    if (!UnaryExpressionHandle(context)) {
        return false;
    }

    if (!UpdateExpressionHandle(context)) {
        return false;
    }

    if (!YieldExpressionHandle(context)) {
        return false;
    }
    return true;
}

/*
 *  Test the scene entry function
 */
static bool ExpressionHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }

    if (!ExpressionEntrance(context)) {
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

    if (!ExpressionHandle(context)) {
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
