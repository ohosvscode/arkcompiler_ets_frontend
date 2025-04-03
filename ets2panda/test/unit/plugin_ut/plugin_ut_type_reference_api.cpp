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
#include <cstring>
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN
/*
 * Covered C API List:
 *   AnnotatedExpressionSetTsTypeAnnotation
 *   ArrayExpressionTypeAnnotationConst
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSNewArrayInstanceExpression
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart
 *   CreateETSTypeReferencePart1
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   CreateStringLiteral1
 *   DestroyConfig
 *   ETSTypeReferenceBaseNameConst
 *   ETSTypeReferencePart
 *   ETSTypeReferencePartConst
 *   ETSTypeReferencePartName
 *   ETSTypeReferencePartNameConst
 *   ETSTypeReferencePartPrevious
 *   ETSTypeReferencePartPreviousConst
 *   ETSTypeReferencePartTypeParams
 *   ExpressionAsAnnotatedExpression
 *   ExpressionAsAnnotatedExpressionConst
 *   ExpressionAsLiteral
 *   ExpressionAsLiteralConst
 *   ExpressionAsTypeNode
 *   ExpressionAsTypeNodeConst
 *   ExpressionIsAnnotatedExpressionConst
 *   ExpressionIsGroupedConst
 *   ExpressionIsLiteralConst
 *   ExpressionIsTypeNodeConst
 *   ExpressionSetGrouped
 *   ExpressionToStringConst
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsETSNewArrayInstanceExpression
 *   IsETSTypeReference
 *   IsExpression
 *   IsFunctionDeclaration
 *   MaybeOptionalExpressionClearOptional
 *   MaybeOptionalExpressionIsOptionalConst
 *   ScriptFunctionId
 *   UpdateETSNewArrayInstanceExpression
 *   UpdateETSTypeReference
 *   UpdateETSTypeReferencePart
 *   UpdateETSTypeReferencePart1
 */

static std::string source = R"(
function main() {
    new number[5];
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *expr = nullptr;
static es2panda_AstNode *typeRef = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *g_ctx = nullptr;

static void FindExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindExpression);
        return;
    }
    expr = ast;
}

static void FindTypeReference(es2panda_AstNode *ast)
{
    if (!g_impl->IsETSTypeReference(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTypeReference);
        return;
    }
    typeRef = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMainDef);
        return;
    }
    auto scriptFunc = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    if (scriptFunc == nullptr ||
        std::string("main") != g_impl->IdentifierName(g_ctx, g_impl->ScriptFunctionId(g_ctx, scriptFunc))) {
        return;
    }
    mainScriptFunc = scriptFunc;
}

es2panda_AstNode *TraverseCreate(es2panda_AstNode *ast)
{
    if (g_impl->IsExpression(ast) && g_impl->IsETSNewArrayInstanceExpression(ast)) {
        es2panda_AstNode *arg1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, arg1);
        es2panda_AstNode *typeReference = g_impl->CreateETSTypeReference(g_ctx, part1);
        es2panda_AstNode *dimension = g_impl->CreateNumberLiteral(g_ctx, 1);
        es2panda_AstNode *newExpression = g_impl->CreateETSNewArrayInstanceExpression(g_ctx, typeReference, dimension);
        g_impl->AstNodeSetParent(g_ctx, arg1, newExpression);
        g_impl->AstNodeSetParent(g_ctx, part1, newExpression);
        g_impl->AstNodeSetParent(g_ctx, typeReference, newExpression);
        g_impl->AstNodeSetParent(g_ctx, dimension, newExpression);
        return newExpression;
    }
    return ast;
}

es2panda_AstNode *TraverseUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsExpression(ast) && g_impl->IsETSNewArrayInstanceExpression(ast)) {
        es2panda_AstNode *arg1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *arg2 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart(g_ctx, arg1, arg1, arg2);
        g_impl->UpdateETSTypeReferencePart(g_ctx, part, arg1, arg1, arg2);
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, arg1);
        es2panda_AstNode *part2 = g_impl->UpdateETSTypeReferencePart1(g_ctx, part1, arg2);
        es2panda_AstNode *typeReference1 = g_impl->CreateETSTypeReference(g_ctx, part2);
        es2panda_AstNode *typeReference2 = g_impl->UpdateETSTypeReference(g_ctx, typeReference1, part2);
        es2panda_AstNode *dimension = g_impl->CreateNumberLiteral(g_ctx, 5);
        es2panda_AstNode *updateExpression =
            g_impl->UpdateETSNewArrayInstanceExpression(g_ctx, ast, typeReference2, dimension);
        g_impl->AstNodeSetParent(g_ctx, arg2, updateExpression);
        g_impl->AstNodeSetParent(g_ctx, part2, updateExpression);
        g_impl->AstNodeSetParent(g_ctx, typeReference2, updateExpression);
        g_impl->AstNodeSetParent(g_ctx, dimension, updateExpression);
        return updateExpression;
    }
    return ast;
}

static bool GetTypeReferenceValue(es2panda_Context *context)
{
    es2panda_AstNode *partValue = g_impl->ETSTypeReferencePart(context, typeRef);
    es2panda_AstNode *partValueConst = g_impl->ETSTypeReferencePartConst(context, typeRef);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, partValue), "string") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, partValueConst), "string") == 0)) {
        return false;
    }
    es2panda_AstNode *nameValue = g_impl->ETSTypeReferenceBaseNameConst(context, typeRef);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, nameValue), "string") == 0)) {
        return false;
    }
    es2panda_AstNode *typeParamsValue = g_impl->ETSTypeReferencePartTypeParams(context, typeRef);
    if (typeParamsValue == nullptr) {
        return false;
    }
    es2panda_AstNode *partPrev = g_impl->ETSTypeReferencePartPrevious(context, typeRef);
    const es2panda_AstNode *partPrevConst = g_impl->ETSTypeReferencePartPreviousConst(context, typeRef);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, partPrev), "new string[5]") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(partPrevConst)),
                 "new string[5]") == 0)) {
        return false;
    }
    es2panda_AstNode *partName = g_impl->ETSTypeReferencePartName(context, typeRef);
    const es2panda_AstNode *nameConst = g_impl->ETSTypeReferencePartNameConst(context, typeRef);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, partName), "string") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(nameConst)), "string") == 0)) {
        return false;
    }
    return true;
}

static bool GetExpressionValue(es2panda_Context *context)
{
    g_impl->ExpressionSetGrouped(context, expr);
    if (!g_impl->ExpressionIsGroupedConst(context, expr)) {
        return false;
    }
    es2panda_AstNode *literalValue = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("string"));
    g_impl->ExpressionAsLiteral(context, literalValue);
    const es2panda_AstNode *literalExpr = g_impl->ExpressionAsLiteralConst(context, literalValue);
    if (!g_impl->ExpressionIsLiteralConst(context, const_cast<es2panda_AstNode *>(literalExpr))) {
        return false;
    }
    g_impl->ExpressionAsTypeNode(context, typeRef);
    const es2panda_AstNode *typeNodeExpr = g_impl->ExpressionAsTypeNodeConst(context, typeRef);
    if (!g_impl->ExpressionIsTypeNodeConst(context, const_cast<es2panda_AstNode *>(typeNodeExpr))) {
        return false;
    }
    es2panda_AstNode *annotated = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("annotatedExpression"));
    g_impl->ExpressionAsAnnotatedExpression(context, annotated);
    const es2panda_AstNode *annotatedExpr = g_impl->ExpressionAsAnnotatedExpressionConst(context, annotated);
    if (!g_impl->ExpressionIsAnnotatedExpressionConst(context, const_cast<es2panda_AstNode *>(annotatedExpr))) {
        return false;
    }
    g_impl->MaybeOptionalExpressionClearOptional(context, expr);
    if (g_impl->MaybeOptionalExpressionIsOptionalConst(context, expr)) {
        return false;
    }
    if (!g_impl->ExpressionToStringConst(context, expr)) {
        return false;
    }
    g_impl->AnnotatedExpressionSetTsTypeAnnotation(context, expr, typeRef);
    es2panda_AstNode *typeAnnotationValue = g_impl->ArrayExpressionTypeAnnotationConst(context, expr);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, typeAnnotationValue), "string") == 0)) {
        return false;
    }
    return true;
}

/*
 *  Test the create and update TypeReference API.
 *  Create TypeReference with number
 *  is changed to string
 */
static bool ETSTypeReferenceHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindExpression);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || expr == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseCreate, const_cast<char *>("TraverseCreate"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("number") == std::string::npos) {
        std::cout << "Fail to find create typeReference value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseUpdate, const_cast<char *>("TraverseUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("string") == std::string::npos) {
        std::cout << "Fail to find update typeReference value." << std::endl;
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindTypeReference);
    if (!GetTypeReferenceValue(context) || !GetExpressionValue(context)) {
        std::cout << "Fail to get type reference value or expression value." << std::endl;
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

    g_impl = GetImpl();

    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = g_impl->CreateConfig(argc - 1, args);

    g_ctx = g_impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ETSTypeReferenceHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
