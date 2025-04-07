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
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CallExpressionArguments
 *   CallExpressionArgumentsConst
 *   CallExpressionCallee
 *   CallExpressionCalleeConst
 *   CallExpressionHasTrailingCommaConst
 *   CallExpressionIsETSConstructorCallConst
 *   CallExpressionIsTrailingBlockInNewLineConst
 *   CallExpressionSetCallee
 *   CallExpressionSetIsTrailingBlockInNewLine
 *   CallExpressionSetSignature
 *   CallExpressionSetTrailingBlock
 *   CallExpressionSetTypeParams
 *   CallExpressionSetUncheckedType
 *   CallExpressionSignature
 *   CallExpressionSignatureConst
 *   CallExpressionTrailingBlockConst
 *   CallExpressionTypeParams
 *   CallExpressionTypeParamsConst
 *   CallExpressionUncheckedTypeConst
 *   CreateBlockStatement
 *   CreateCallExpression
 *   CreateCallExpression1
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSPrimitiveType
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart1
 *   CreateFunctionSignature
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   CreateNumberType
 *   CreateScriptFunction
 *   CreateSignature
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsCallExpression
 *   IsFunctionDeclaration
 *   ScriptFunctionId
 *   UpdateCallExpression
 *   UpdateCallExpression1
 */

static std::string source = R"(
function add(a: number, b: number) {
    return a + b;
}

function main() {
    add(1, 2);
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *callExpr = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *g_ctx = nullptr;

static void FindCallExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsCallExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindCallExpression);
        return;
    }
    callExpr = ast;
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
    if (g_impl->IsCallExpression(ast)) {
        es2panda_AstNode *calleeValue = g_impl->CallExpressionCallee(g_ctx, ast);
        if (strcmp(g_impl->AstNodeDumpEtsSrcConst(g_ctx, calleeValue), "add") == 0) {
            es2panda_AstNode *callee = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("add"));
            es2panda_AstNode *arg1 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 4));
            es2panda_AstNode *arg2 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 5));
            es2panda_AstNode *arguments[] = {arg1, arg2};
            es2panda_AstNode *callExpression =
                g_impl->CreateCallExpression(g_ctx, callee, arguments, 2, nullptr, false, true);
            g_impl->AstNodeSetParent(g_ctx, callee, callExpression);
            g_impl->AstNodeSetParent(g_ctx, arg1, callExpression);
            g_impl->AstNodeSetParent(g_ctx, arg2, callExpression);
            return callExpression;
        }
    }
    return ast;
}

es2panda_AstNode *TraverseUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsCallExpression(ast)) {
        es2panda_AstNode *calleeValue = g_impl->CallExpressionCallee(g_ctx, ast);
        if (strcmp(g_impl->AstNodeDumpEtsSrcConst(g_ctx, calleeValue), "add") == 0) {
            es2panda_AstNode *updateCallee = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("add"));
            es2panda_AstNode *arg1 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 8));
            es2panda_AstNode *arg2 = static_cast<es2panda_AstNode *>(g_impl->CreateNumberLiteral(g_ctx, 9));
            es2panda_AstNode *arguments[] = {arg1, arg2};
            es2panda_AstNode *updateCallExpression =
                g_impl->UpdateCallExpression(g_ctx, ast, updateCallee, arguments, 2, nullptr, false, true);
            g_impl->AstNodeSetParent(g_ctx, updateCallee, updateCallExpression);
            g_impl->AstNodeSetParent(g_ctx, arg1, updateCallExpression);
            g_impl->AstNodeSetParent(g_ctx, arg2, updateCallExpression);
            return updateCallExpression;
        }
    }
    return ast;
}

es2panda_AstNode *TraverseCreate1(es2panda_AstNode *ast)
{
    if (g_impl->IsCallExpression(ast)) {
        es2panda_AstNode *calleeValue = g_impl->CallExpressionCallee(g_ctx, ast);
        if (strcmp(g_impl->AstNodeDumpEtsSrcConst(g_ctx, calleeValue), "add") == 0) {
            es2panda_AstNode *callExpression = g_impl->CreateCallExpression1(g_ctx, callExpr);
            return callExpression;
        }
    }
    return ast;
}

es2panda_AstNode *TraverseUpdate1(es2panda_AstNode *ast)
{
    if (g_impl->IsCallExpression(ast)) {
        es2panda_AstNode *calleeValue = g_impl->CallExpressionCallee(g_ctx, ast);
        if (strcmp(g_impl->AstNodeDumpEtsSrcConst(g_ctx, calleeValue), "add") == 0) {
            es2panda_AstNode *updateCallExpression = g_impl->UpdateCallExpression1(g_ctx, ast, callExpr);
            return updateCallExpression;
        }
    }
    return ast;
}

static bool GetCallExpressionValue(es2panda_Context *context, es2panda_Signature *signatureInit,
                                   es2panda_Type *numberType)
{
    es2panda_AstNode *calleeValue = g_impl->CallExpressionCallee(context, callExpr);
    const es2panda_AstNode *calleeConst = g_impl->CallExpressionCalleeConst(context, callExpr);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, calleeValue), "add") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(calleeConst)), "add") == 0)) {
        return false;
    }
    es2panda_Signature *signature = g_impl->CallExpressionSignature(context, callExpr);
    es2panda_Signature *signatureConst = g_impl->CallExpressionSignatureConst(context, callExpr);
    if ((signature != signatureInit) || (signatureConst != signatureInit)) {
        return false;
    }
    es2panda_AstNode *params = g_impl->CallExpressionTypeParams(context, callExpr);
    const es2panda_AstNode *params1 = g_impl->CallExpressionTypeParamsConst(context, callExpr);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, params), "number") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(params1)), "number") == 0)) {
        return false;
    }
    es2panda_Type *uncheckedType = g_impl->CallExpressionUncheckedTypeConst(context, callExpr);
    if (uncheckedType != numberType) {
        return false;
    }
    es2panda_AstNode *trailingBlockValue = g_impl->CallExpressionTrailingBlockConst(context, callExpr);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, trailingBlockValue), "trailingBlock") == 0)) {
        return false;
    }
    size_t argumentsLen = 0;
    es2panda_AstNode **arguments = g_impl->CallExpressionArguments(context, callExpr, &argumentsLen);
    es2panda_AstNode **argumentsConst = g_impl->CallExpressionArgumentsConst(context, callExpr, &argumentsLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, arguments[0]), "4") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, argumentsConst[1]), "5") == 0)) {
        return false;
    }
    if (!g_impl->CallExpressionHasTrailingCommaConst(context, callExpr) ||
        !g_impl->CallExpressionIsTrailingBlockInNewLineConst(context, callExpr) ||
        g_impl->CallExpressionIsETSConstructorCallConst(context, callExpr)) {
        return false;
    }
    return true;
}

/*
 *  Test the create and update call expression API.
 *  Create callExpression with add(4, 5)
 *  is changed to add(8, 9)
 */
static bool CallExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindCallExpression);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || callExpr == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseCreate, const_cast<char *>("TraverseCreate"));
    g_impl->AstNodeIterateConst(context, ast, FindCallExpression);
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("add(4, 5);") == std::string::npos) {
        std::cout << "Fail to find create callExpression value." << std::endl;
        return false;
    }
    es2panda_AstNode *setCallee = g_impl->CreateIdentifier1(context, const_cast<char *>("add"));
    g_impl->CallExpressionSetCallee(context, callExpr, setCallee);
    es2panda_SignatureInfo *signatureInfo = nullptr;
    es2panda_Type *numberType = g_impl->CreateNumberType(context);
    es2panda_AstNode *intType = g_impl->CreateETSPrimitiveType(context, PRIMITIVE_TYPE_INT);
    es2panda_FunctionSignature *sig = g_impl->CreateFunctionSignature(context, nullptr, nullptr, 0, intType, false);
    es2panda_AstNode *body = g_impl->CreateBlockStatement(context, nullptr, 0);
    es2panda_AstNode *func = g_impl->CreateScriptFunction(context, body, sig, 0, 0);
    es2panda_Signature *signatureInit = g_impl->CreateSignature(context, signatureInfo, numberType, func);
    g_impl->CallExpressionSetSignature(context, callExpr, signatureInit);
    es2panda_AstNode *arg1 = g_impl->CreateIdentifier1(context, const_cast<char *>("number"));
    es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(context, arg1);
    es2panda_AstNode *typeReference = g_impl->CreateETSTypeReference(context, part1);
    g_impl->CallExpressionSetTypeParams(context, callExpr, typeReference);
    g_impl->CallExpressionSetUncheckedType(context, callExpr, numberType);
    es2panda_AstNode *trailingBlock = g_impl->CreateIdentifier1(context, const_cast<char *>("trailingBlock"));
    g_impl->CallExpressionSetTrailingBlock(context, callExpr, trailingBlock);
    g_impl->CallExpressionSetIsTrailingBlockInNewLine(context, callExpr, true);
    if (!GetCallExpressionValue(context, signatureInit, numberType)) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindCallExpression);
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseUpdate, const_cast<char *>("TraverseUpdate"));
    g_impl->AstNodeIterateConst(context, ast, FindCallExpression);
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseCreate1, const_cast<char *>("TraverseCreate1"));
    g_impl->AstNodeIterateConst(context, ast, FindCallExpression);
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseUpdate1, const_cast<char *>("TraverseUpdate1"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("add(8, 9);") == std::string::npos) {
        std::cout << "Fail to find update callExpression value." << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, CallExpressionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}

// NOLINTEND
