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
 *   es2panda_Type *(*CreateDoubleType1)(es2panda_Context *context, double value);
 *   bool (*IsETSNewArrayInstanceExpression)(es2panda_AstNode *ast);
 *   es2panda_AstNode *(*CreateETSNewArrayInstanceExpression)(es2panda_Context *context,
 *                                                            es2panda_AstNode *typeReference,
 *                                                            es2panda_AstNode *dimension);
 *   es2panda_AstNode *(*UpdateETSNewArrayInstanceExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                            es2panda_AstNode *typeReference,
 *                                                            es2panda_AstNode *dimension);
 *   es2panda_AstNode *(*ETSNewArrayInstanceExpressionTypeReference)(es2panda_Context *context,
 *                                                                   es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ETSNewArrayInstanceExpressionTypeReferenceConst)(es2panda_Context *context,
 *                                                                              es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ETSNewArrayInstanceExpressionDimension)(es2panda_Context *context,
 *                                                               es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ETSNewArrayInstanceExpressionDimensionConst)(es2panda_Context *context,
 *                                                                          es2panda_AstNode *classInstance);
 *   es2panda_Signature *(*ETSNewArrayInstanceExpressionSignatureConst)(es2panda_Context *context,
 *                                                                      es2panda_AstNode *classInstance);
 *   es2panda_Signature *(*ETSNewArrayInstanceExpressionSignature)(es2panda_Context *context,
 *                                                                 es2panda_AstNode *classInstance);
 *   void (*ETSNewArrayInstanceExpressionSetDimension)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                     es2panda_AstNode *dimension);
 *   void (*ETSNewArrayInstanceExpressionSetSignature)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                     es2panda_Signature *signature);
 */

static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { \nlet arr = new int[10];\n }");

static es2panda_AstNode *newArrayExpr = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

static void FindNewArrayInstanceExpression(es2panda_AstNode *ast)
{
    if (!impl->IsETSNewArrayInstanceExpression(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindNewArrayInstanceExpression);
        return;
    }
    newArrayExpr = ast;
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

static bool ETSArrayExpressionHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindNewArrayInstanceExpression);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || newArrayExpr == nullptr) {
        return false;
    }
    auto *number = impl->CreateNumberLiteral(context, 5);
    es2panda_AstNode *dimensionInit = reinterpret_cast<es2panda_AstNode *>(number);
    es2panda_AstNode *newArrayExpression =
        impl->CreateETSNewArrayInstanceExpression(context, newArrayExpr, dimensionInit);
    std::cout << impl->AstNodeDumpJSONConst(context, newArrayExpression) << std::endl;

    es2panda_AstNode *type = impl->ETSNewArrayInstanceExpressionTypeReference(context, newArrayExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, type) << std::endl;
    const es2panda_AstNode *typeConst =
        impl->ETSNewArrayInstanceExpressionTypeReferenceConst(context, newArrayExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(typeConst)) << std::endl;

    auto *numberLiteral = impl->CreateNumberLiteral(context, 8);
    es2panda_AstNode *dimension = reinterpret_cast<es2panda_AstNode *>(numberLiteral);
    impl->ETSNewArrayInstanceExpressionSetDimension(context, newArrayExpression, dimension);
    es2panda_AstNode *resultDimension = impl->ETSNewArrayInstanceExpressionDimension(context, newArrayExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, resultDimension) << std::endl;
    const es2panda_AstNode *dimensionConst =
        impl->ETSNewArrayInstanceExpressionDimensionConst(context, newArrayExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(dimensionConst)) << std::endl;

    es2panda_SignatureInfo *signatureInfo = nullptr;
    es2panda_Type *doubleType1 = impl->CreateDoubleType1(context, 6);
    es2panda_Signature *signatureInit = impl->CreateSignature(context, signatureInfo, doubleType1, mainScriptFunc);
    impl->ETSNewArrayInstanceExpressionSetSignature(context, newArrayExpression, signatureInit);
    es2panda_Signature *signature = impl->ETSNewArrayInstanceExpressionSignature(context, newArrayExpression);
    std::cout << signature << std::endl;
    const es2panda_Signature *signatureConst =
        impl->ETSNewArrayInstanceExpressionSignatureConst(context, newArrayExpression);
    std::cout << const_cast<es2panda_Signature *>(signatureConst) << std::endl;

    es2panda_AstNode *updateArrayExpression =
        impl->UpdateETSNewArrayInstanceExpression(context, newArrayExpr, type, dimensionInit);
    std::cout << impl->AstNodeDumpJSONConst(context, updateArrayExpression) << std::endl;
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
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!ETSArrayExpressionHandle(context)) {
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
