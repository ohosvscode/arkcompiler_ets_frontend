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
#include <ir/expression.h>

// NOLINTBEGIN

/**
 * Covered C API List:
 *
 *   es2panda_AstNode *(*CreateAssignmentExpression)(es2panda_Context *context, es2panda_AstNode *left,
 *                                                   es2panda_AstNode *right, Es2pandaTokenType assignmentOperator);
 *   es2panda_AstNode *(*UpdateAssignmentExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                   es2panda_AstNode *left, es2panda_AstNode *right,
 *                                                   Es2pandaTokenType assignmentOperator);
 *   es2panda_AstNode *(*CreateAssignmentExpression1)(es2panda_Context *context, Es2pandaAstNodeType type,
 *                                                    es2panda_AstNode *left, es2panda_AstNode *right,
 *                                                    Es2pandaTokenType assignmentOperator);
 *   es2panda_AstNode *(*UpdateAssignmentExpression1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                    Es2pandaAstNodeType type, es2panda_AstNode *left,
 *                                                    es2panda_AstNode *right, Es2pandaTokenType assignmentOperator);
 *   bool (*IsAssignmentExpression)(es2panda_AstNode *ast);
 *   const es2panda_AstNode *(*AssignmentExpressionLeftConst)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*AssignmentExpressionLeft)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*AssignmentExpressionRight)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*AssignmentExpressionRightConst)(es2panda_Context *context,
 *                                                             es2panda_AstNode *classInstance);
 *   void (*AssignmentExpressionSetRight)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                        es2panda_AstNode *expr);
 *   Es2pandaTokenType (*AssignmentExpressionOperatorTypeConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *   Es2pandaTokenType (*AssignmentExpressionSetOperatorType)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance,
 *                                                            Es2pandaTokenType tokenType);
 *   void (*AssignmentExpressionSetResult)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                         es2panda_AstNode *expr);
 *   bool (*AssignmentExpressionIsLogicalExtendedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_Variable *(*AssignmentExpressionTarget)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_Variable *(*AssignmentExpressionTargetConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*AssignmentExpressionConvertibleToAssignmentPatternLeft)(es2panda_Context *context,
 *                                                                  es2panda_AstNode *classInstance,
 *                                                                  bool mustBePattern);
 *   bool (*AssignmentExpressionConvertibleToAssignmentPatternRight)(es2panda_Context *context,
 *                                                                   es2panda_AstNode *classInstance);
 *   bool (*AssignmentExpressionConvertibleToAssignmentPattern)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance, bool mustBePattern);
 *   void (*AssignmentExpressionSetLeft)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                       es2panda_AstNode *expr);
 *   const es2panda_AstNode *(*AssignmentExpressionResultConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*AssignmentExpressionResult)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*AssignmentExpressionSetIgnoreConstAssign)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*AssignmentExpressionIsIgnoreConstAssignConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *
 */

static es2panda_Impl *impl = nullptr;

static es2panda_AstNode *assignmentExpr = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

static void FindAssignmentExpression(es2panda_AstNode *ast)
{
    if (!impl->IsAssignmentExpression(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindAssignmentExpression);
        return;
    }
    assignmentExpr = ast;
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

void printVarInfo(es2panda_Context *context, es2panda_Variable *var)
{
    if (var == NULL) {
        return;
    }
    es2panda_Type *varType = impl->VariableTsTypeConst(context, var);
    if (varType != NULL) {
        impl->TypeToStringConst(context, varType);
    }
    es2panda_Declaration *varDeclaration = impl->VariableDeclaration(context, var);
    if (varDeclaration != NULL) {
        es2panda_AstNode *declNode = impl->DeclNode(context, varDeclaration);
        if (declNode != NULL) {
            std::cout << impl->AstNodeDumpJSONConst(context, declNode) << std::endl;
        }
    }
}

void GetAssignmentExpressionValue(es2panda_Context *context, es2panda_AstNode *assignmentExpression)
{
    es2panda_AstNode *resultLeftValue = impl->AssignmentExpressionLeft(context, assignmentExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, resultLeftValue) << std::endl;
    const es2panda_AstNode *resultLeftConst = impl->AssignmentExpressionLeftConst(context, assignmentExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(resultLeftConst)) << std::endl;

    es2panda_AstNode *resultRightValue = impl->AssignmentExpressionRight(context, assignmentExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, resultRightValue) << std::endl;
    const es2panda_AstNode *resultRightConst = impl->AssignmentExpressionRightConst(context, assignmentExpression);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(resultRightConst)) << std::endl;
    impl->AssignmentExpressionResult(context, assignmentExpression);
    impl->AssignmentExpressionResultConst(context, assignmentExpression);
    Es2pandaTokenType operatorType = impl->AssignmentExpressionOperatorTypeConst(context, assignmentExpression);
    std::cout << operatorType << std::endl;

    es2panda_Variable *target = impl->AssignmentExpressionTarget(context, assignmentExpression);
    printVarInfo(context, target);
    es2panda_Variable *targetConst = impl->AssignmentExpressionTargetConst(context, assignmentExpression);
    printVarInfo(context, targetConst);
}

static bool AssignmentExpressionHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    ctx = context;
    impl->AstNodeIterateConst(context, Ast, FindAssignmentExpression);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || assignmentExpr == nullptr) {
        return false;
    }
    es2panda_AstNode *left = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 4));
    es2panda_AstNode *right = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 5));
    Es2pandaTokenType operatorType = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_LESS_THAN;
    es2panda_AstNode *assignmentExpression = impl->CreateAssignmentExpression(context, left, right, operatorType);
    std::cout << impl->AstNodeDumpJSONConst(context, assignmentExpression) << std::endl;
    Es2pandaAstNodeType nodeType = Es2pandaAstNodeType::AST_NODE_TYPE_SUPER_EXPRESSION;
    es2panda_AstNode *assignmentExpression1 =
        impl->CreateAssignmentExpression1(context, nodeType, left, right, operatorType);
    std::cout << impl->AstNodeDumpJSONConst(context, assignmentExpression1) << std::endl;
    es2panda_AstNode *leftValue = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 8));
    impl->AssignmentExpressionSetLeft(context, assignmentExpression, leftValue);
    es2panda_AstNode *rightValue = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 7));
    impl->AssignmentExpressionSetRight(context, assignmentExpression, rightValue);
    es2panda_AstNode *result = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 10));
    impl->AssignmentExpressionSetResult(context, assignmentExpression, result);
    Es2pandaTokenType operatorValue = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_GREATER_THAN;
    impl->AssignmentExpressionSetOperatorType(context, assignmentExpression, operatorValue);
    GetAssignmentExpressionValue(context, assignmentExpression);
    impl->AssignmentExpressionSetIgnoreConstAssign(context, assignmentExpression);
    if (!impl->AssignmentExpressionIsIgnoreConstAssignConst(context, assignmentExpression)) {
        return false;
    }
    Es2pandaTokenType value = static_cast<Es2pandaTokenType>(ark::es2panda::lexer::TokenType::PUNCTUATOR_LOGICAL_AND);
    impl->AssignmentExpressionSetOperatorType(context, assignmentExpression, value);
    if (!impl->AssignmentExpressionIsLogicalExtendedConst(context, assignmentExpression) ||
        !impl->AssignmentExpressionConvertibleToAssignmentPattern(context, assignmentExpression, true) ||
        !impl->AssignmentExpressionConvertibleToAssignmentPatternLeft(context, assignmentExpression, true) ||
        !impl->AssignmentExpressionConvertibleToAssignmentPatternRight(context, assignmentExpression)) {
        return false;
    }
    es2panda_AstNode *leftUpdate = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 11));
    es2panda_AstNode *rightUpdate = static_cast<es2panda_AstNode *>(impl->CreateNumberLiteral(context, 12));
    Es2pandaTokenType operatorUpdate = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_LESS_THAN;
    es2panda_AstNode *assignmentExpressionUpdate =
        impl->UpdateAssignmentExpression(context, assignmentExpression, leftUpdate, rightUpdate, operatorUpdate);
    std::cout << impl->AstNodeDumpJSONConst(context, assignmentExpressionUpdate) << std::endl;
    es2panda_AstNode *assignmentExpressionUpdate1 = impl->UpdateAssignmentExpression1(
        context, assignmentExpression1, nodeType, leftUpdate, rightUpdate, operatorUpdate);
    std::cout << impl->AstNodeDumpJSONConst(context, assignmentExpressionUpdate1) << std::endl;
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
    auto context = impl->CreateContextFromFile(config, argv[argc - 1]);
    if (context != nullptr) {
        std::cout << "CREATE CONTEXT SUCCESS" << std::endl;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!AssignmentExpressionHandle(context)) {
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
