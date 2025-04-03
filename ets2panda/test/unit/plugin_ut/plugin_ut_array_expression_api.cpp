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
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or g_implied.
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
 *   ArrayExpressionConvertibleToArrayPattern
 *   ArrayExpressionDecoratorsConst
 *   ArrayExpressionElements
 *   ArrayExpressionElementsConst
 *   ArrayExpressionGetPreferredType
 *   ArrayExpressionGetPreferredTypeConst
 *   ArrayExpressionIsDeclarationConst
 *   ArrayExpressionIsOptionalConst
 *   ArrayExpressionSetDeclaration
 *   ArrayExpressionSetElements
 *   ArrayExpressionSetOptional
 *   ArrayExpressionSetPreferredType
 *   ArrayExpressionSetTsTypeAnnotation
 *   ArrayExpressionTypeAnnotationConst
 *   ArrayExpressionValidateExpression
 *   AstNodeDumpEtsSrcConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   BlockStatementSetStatements
 *   CreateArrayExpression
 *   CreateArrayExpression1
 *   CreateConfig
 *   CreateContextFromString
 *   CreateExpressionStatement
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   CreateNumberLiteralType
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsArrayExpression
 *   IsFunctionDeclaration
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   UpdateArrayExpression
 *   UpdateArrayExpression1
 */

static std::string source = R"(
function main() {
    let arr = [1, 2, 3];
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *arrExpr = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *g_ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindArrayExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsArrayExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindArrayExpression);
        return;
    }
    arrExpr = ast;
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

static void changeParent(es2panda_AstNode *child)
{
    g_impl->AstNodeSetParent(newCtx, child, parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    newCtx = context;
    parNode = node;
    g_impl->AstNodeIterateConst(context, node, changeParent);
}

static bool SetAndGetArrayExpressionValue(es2panda_Context *context)
{
    es2panda_AstNode *arg4 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(context, 8));
    es2panda_AstNode *arg5 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(context, 9));
    es2panda_AstNode *arguments1[] = {arg4, arg5};
    int32_t argumentsLen = 2;
    g_impl->ArrayExpressionSetElements(context, arrExpr, arguments1, argumentsLen);
    g_impl->ArrayExpressionSetDeclaration(context, arrExpr);
    g_impl->ArrayExpressionSetOptional(context, arrExpr, true);
    es2panda_Type *numberType1 = g_impl->CreateNumberLiteralType(context, 6);
    g_impl->ArrayExpressionSetPreferredType(context, arrExpr, numberType1);
    es2panda_AstNode *typeAnnotation = g_impl->CreateIdentifier1(context, const_cast<char *>("number"));
    g_impl->ArrayExpressionSetTsTypeAnnotation(context, arrExpr, typeAnnotation);
    g_impl->ArrayExpressionValidateExpression(context, arrExpr);
    size_t elementsLen = 0;
    es2panda_AstNode **elements = g_impl->ArrayExpressionElements(context, arrExpr, &elementsLen);
    es2panda_AstNode **elementsConst = g_impl->ArrayExpressionElementsConst(context, arrExpr, &elementsLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, elements[0]), "8") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, elementsConst[1]), "9") == 0)) {
        return false;
    }
    es2panda_Type *typeValue = g_impl->ArrayExpressionGetPreferredType(context, arrExpr);
    const es2panda_Type *typeValueConst = g_impl->ArrayExpressionGetPreferredTypeConst(context, arrExpr);
    if ((typeValue == nullptr) || (typeValueConst == nullptr)) {
        std::cout << "The preferredType is nullptr." << std::endl;
        return false;
    }
    size_t decoratorsLen = 0;
    es2panda_AstNode **decorators = g_impl->ArrayExpressionDecoratorsConst(context, arrExpr, &decoratorsLen);
    if (!decorators) {
        std::cout << "The decorators is nullptr." << std::endl;
        return false;
    }
    es2panda_AstNode *typeAnnotationVal = g_impl->ArrayExpressionTypeAnnotationConst(context, arrExpr);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, typeAnnotationVal), "number") == 0)) {
        return false;
    }
    return true;
}

/*
 *  Test the create and update array expression API.
 *  Create arrayExpression with [4, 5, 6]
 *  is changed to [10, 11]
 */
static bool ArrayExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *arg1 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(context, 4));
    es2panda_AstNode *arg2 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(context, 5));
    es2panda_AstNode *arguments[] = {arg1, arg2};
    es2panda_AstNode *arrayExpression = g_impl->CreateArrayExpression(context, arguments, 2);
    g_impl->AstNodeIterateConst(context, ast, FindArrayExpression);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || arrExpr == nullptr) {
        return false;
    }
    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    es2panda_AstNode *exprStatement = g_impl->CreateExpressionStatement(context, arrayExpression);
    es2panda_AstNode *newMainStatements[1] = {exprStatement};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindArrayExpression);
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("[4, 5];") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }
    if (!SetAndGetArrayExpressionValue(context) || !g_impl->ArrayExpressionIsDeclarationConst(context, arrExpr) ||
        !g_impl->ArrayExpressionIsOptionalConst(context, arrExpr) ||
        g_impl->ArrayExpressionConvertibleToArrayPattern(context, arrExpr)) {
        return false;
    }
    g_impl->ArrayExpressionValidateExpression(context, arrayExpression);
    es2panda_AstNode *arg6 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(context, 10));
    es2panda_AstNode *arg7 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(context, 11));
    es2panda_AstNode *arguments2[] = {arg6, arg7};
    es2panda_AstNode *updateArrayExpression = g_impl->UpdateArrayExpression(context, arrayExpression, arguments2, 2);
    Es2pandaAstNodeType nodeType = Es2pandaAstNodeType::AST_NODE_TYPE_DECORATOR;
    es2panda_AstNode *arrayExpression1 = g_impl->CreateArrayExpression1(context, nodeType, arguments, 2, true);
    es2panda_AstNode *updateArrayExpression1 =
        g_impl->UpdateArrayExpression1(context, arrayExpression1, nodeType, arguments2, 2, false);
    exprStatement = g_impl->CreateExpressionStatement(context, updateArrayExpression);
    es2panda_AstNode *exprStatement1 = g_impl->CreateExpressionStatement(context, updateArrayExpression1);
    es2panda_AstNode *newMainStatements1[2] = {exprStatement, exprStatement1};
    g_impl->BlockStatementSetStatements(context, mainFuncBody, newMainStatements1, 2U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("[10, 11];") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ArrayExpressionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}

// NOLINTEND
