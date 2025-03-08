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
 *   void (*CheckerContextAddCapturedVar)(es2panda_Context *context, es2panda_CheckerContext *classInstance,
 *                                        es2panda_Variable *var, es2panda_SourcePosition *pos);
 *   es2panda_AstNode *(*CheckerContextContainingLambdaConst)(es2panda_Context *context,
 *                                                            es2panda_CheckerContext *classInstance);
 *   void (*CheckerContextSetContainingLambda)(es2panda_Context *context, es2panda_CheckerContext *classInstance,
 *                                             es2panda_AstNode *containingLambda);
 *   void (*CheckerContextClearSmartCasts)(es2panda_Context *context, es2panda_CheckerContext *classInstance);
 *   void (*CheckerContextRemoveSmartCast)(es2panda_Context *context, es2panda_CheckerContext *classInstance,
 *                                         es2panda_Variable *variable);
 *   es2panda_Type *(*CheckerContextGetSmartCastConst)(es2panda_Context *context,
 *                                                     es2panda_CheckerContext *classInstance,
 *                                                     es2panda_Variable *variable);
 *   void (*CheckerContextEnterPath)(es2panda_Context *context, es2panda_CheckerContext *classInstance);
 *   void (*CheckerContextCheckTestSmartCastCondition)(es2panda_Context *context,
 *                                                     es2panda_CheckerContext *classInstance,
 *                                                     Es2pandaTokenType operatorType);
 *   void (*CheckerContextCheckIdentifierSmartCastCondition)(es2panda_Context *context,
 *                                                           es2panda_CheckerContext *classInstance,
 *                                                           es2panda_AstNode *identifier);
 *   void (*CheckerContextCheckUnarySmartCastCondition)(es2panda_Context *context,
 *                                                      es2panda_CheckerContext *classInstance,
 *                                                      es2panda_AstNode *unaryExpression);
 *   void (*CheckerContextCheckBinarySmartCastCondition)(es2panda_Context *context,
 *                                                       es2panda_CheckerContext *classInstance,
 *                                                       es2panda_AstNode *binaryExpression);
 *   void (*CheckerContextOnBreakStatement)(es2panda_Context *context, es2panda_CheckerContext *classInstance,
 *                                          es2panda_AstNode *breakStatement);
 *   void (*CheckerContextCombineBreakSmartCasts)(es2panda_Context *context, es2panda_CheckerContext *classInstance,
 *                                                es2panda_AstNode *targetStatement);
 *   es2panda_CheckerContext *(*CreateCheckerContext)(es2panda_Context *context, Es2pandaCheckerStatus newStatus);
 *   es2panda_CheckerContext *(*CreateCheckerContext1)(es2panda_Context *context, Es2pandaCheckerStatus newStatus,
 *                                                     es2panda_Type *containingClass);
 *   es2panda_CheckerContext *(*CreateCheckerContext2)(es2panda_Context *context, Es2pandaCheckerStatus newStatus,
 *                                                     es2panda_Type *containingClass,
 *                                                     es2panda_Signature *containingSignature);
 *   const es2panda_Variable **(*CheckerContextCapturedVarsConst)(es2panda_Context *context,
 *                                                                es2panda_CheckerContext *classInstance,
 *                                                                es2panda_SourcePosition ***arenaMapValueArray,
 *                                                                size_t *returnTypeLen);
 *   const es2panda_Variable **(*CheckerContextCapturedVars)(es2panda_Context *context,
 *                                                           es2panda_CheckerContext *classInstance,
 *                                                           es2panda_SourcePosition ***arenaMapValueArray,
 *                                                           size_t *returnTypeLen);
 *   Es2pandaCheckerStatus (*CheckerContextStatusConst)(es2panda_Context *context,
 *                                                      es2panda_CheckerContext *classInstance);
 *   es2panda_Type *(*CheckerContextContainingClassConst)(es2panda_Context *context,
 *                                                        es2panda_CheckerContext *classInstance);
 *   es2panda_Signature *(*CheckerContextContainingSignatureConst)(es2panda_Context *context,
 *                                                                 es2panda_CheckerContext *classInstance);
 *   Es2pandaCheckerStatus (*CheckerContextStatus)(es2panda_Context *context, es2panda_CheckerContext *classInstance);
 *   void (*CheckerContextSetContainingSignature)(es2panda_Context *context, es2panda_CheckerContext *classInstance,
 *                                                es2panda_Signature *containingSignature);
 *   void (*CheckerContextSetContainingClass)(es2panda_Context *context, es2panda_CheckerContext *classInstance,
 *                                            es2panda_Type *containingClass);
 *
 */
static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { \nlet a = 5;\n }");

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

static bool CheckerContext1Handle(es2panda_Context *context)
{
    es2panda_CheckerContext *classContext = impl->CreateCheckerContext(
        context, Es2pandaCheckerStatus::CHECKER_STATUS_NO_OPTS);
    es2panda_Type *containingClass = impl->CheckerContextContainingClassConst(context, classContext);
    impl->CheckerContextSetContainingClass(context, classContext, containingClass);
    es2panda_CheckerContext *classContext1 = impl->CreateCheckerContext1(
        context, Es2pandaCheckerStatus::CHECKER_STATUS_NO_OPTS, containingClass);
    if (classContext1 == nullptr) {
        return false;
    }

    es2panda_Signature *signature = impl->CheckerContextContainingSignatureConst(context, classContext);
    impl->CheckerContextSetContainingSignature(context, classContext, signature);
    es2panda_CheckerContext *classContext2 = impl->CreateCheckerContext2(
        context, Es2pandaCheckerStatus::CHECKER_STATUS_NO_OPTS, containingClass, signature);
    if (classContext2 == nullptr) {
        return false;
    }

    impl->CheckerContextEnterPath(context, classContext2);
    size_t index = 0;
    size_t line = 0;
    es2panda_Variable *var = impl->AstNodeVariableConst(context, mainScriptFunc);
    es2panda_SourcePosition *position = impl->CreateSourcePosition(context, index, line);
    impl->CheckerContextAddCapturedVar(context, classContext, var, position);

    size_t typeLen1 = 0;
    es2panda_SourcePosition **arenaMapValueArray1 = nullptr;
    const es2panda_Variable **capturedVarsconst = impl->CheckerContextCapturedVarsConst(
        context, classContext, &arenaMapValueArray1, &typeLen1);
    if (capturedVarsconst == nullptr) {
        return false;
    }
    return true;
}

static bool CheckerContext2Handle(es2panda_Context *context)
{
    es2panda_CheckerContext *classContext = impl->CreateCheckerContext(
        context, Es2pandaCheckerStatus::CHECKER_STATUS_NO_OPTS);
    es2panda_Variable *var = impl->AstNodeVariableConst(context, mainScriptFunc);
    size_t typeLen2 = 0;
    es2panda_SourcePosition **arenaMapValueArray2 = nullptr;
    const es2panda_Variable **capturedVars = impl->CheckerContextCapturedVars(
        context, classContext, &arenaMapValueArray2, &typeLen2);
    if (capturedVars == nullptr) {
        return false;
    }

    impl->CheckerContextSetContainingLambda(context, classContext, letStatement);
    impl->CheckerContextCombineBreakSmartCasts(context, classContext, letStatement);
    es2panda_AstNode *Checkerlamda = impl->CheckerContextContainingLambdaConst(context, classContext);
    if (Checkerlamda == nullptr) {
        return false;
    }

    impl->CheckerContextStatusConst(context, classContext);
    impl->CheckerContextStatus(context, classContext);
    impl->CheckerContextCheckTestSmartCastCondition(context, classContext, Es2pandaTokenType::TOKEN_TYPE_EOS);
    impl->CheckerContextCheckIdentifierSmartCastCondition(context, classContext, letStatement);
    impl->CheckerContextCheckUnarySmartCastCondition(context, classContext, letStatement);
    impl->CheckerContextCheckBinarySmartCastCondition(context, classContext, letStatement);
    impl->CheckerContextRemoveSmartCast(context, classContext, var);
    impl->CheckerContextClearSmartCasts(context, classContext);
    return true;
}

static bool CheckerContextHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }
    CheckerContext1Handle(context);
    CheckerContext2Handle(context);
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
    std::cout << "LOAD SUCCESS" << std::endl;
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

    if (!CheckerContextHandle(context)) {
        std::cerr << "FAILED TO execute on AfterBind phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    if (!CheckerContextHandle(context)) {
        std::cerr << "FAILED TO execute on AfterCheck phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    if (!CheckerContextHandle(context)) {
        std::cerr << "FAILED TO execute on AfterLowering phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->DestroyConfig(config);
    return 0;
}
// NOLINTEND
