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
 *   es2panda_AstNode *(*CreateAssertStatement)(es2panda_Context *context, es2panda_AstNode *test,
 *                                              es2panda_AstNode *second);
 *   es2panda_AstNode *(*UpdateAssertStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *test, es2panda_AstNode *second);
 *   const es2panda_AstNode *(*AssertStatementTestConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*AssertStatementTest)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*AssertStatementSecondConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateBlockStatement)(es2panda_Context *context, es2panda_AstNode **statementList,
 *                                             size_t statementListLen);
 *   es2panda_AstNode *(*UpdateBlockStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                             es2panda_AstNode **statementList, size_t statementListLen);
 *   void (*BlockStatementSetScope)(es2panda_Context *context, es2panda_AstNode *classInstance, es2panda_Scope *scope);
 *   es2panda_AstNode **(*BlockStatementStatementsConst)(es2panda_Context *context,
 *                                                       es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *   es2panda_AstNode **(*BlockStatementStatements)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                  size_t *returnTypeLen);
 *   void (*BlockStatementSetStatements)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                       es2panda_AstNode **statementList, size_t statementListLen);
 *   void (*BlockStatementAddTrailingBlock)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                          es2panda_AstNode *stmt, es2panda_AstNode *trailingBlock);
 *   es2panda_AstNode *(*CreateBreakStatement)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateBreakStatement)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateBreakStatement1)(es2panda_Context *context, es2panda_AstNode *ident);
 *   es2panda_AstNode *(*UpdateBreakStatement1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *ident);
 *   const es2panda_AstNode *(*BreakStatementIdentConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*BreakStatementIdent)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*BreakStatementTargetConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*BreakStatementSetTarget)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                   es2panda_AstNode *target);
 *   es2panda_AstNode *(*CreateClassDeclaration)(es2panda_Context *context, es2panda_AstNode *def);
 *   es2panda_AstNode *(*UpdateClassDeclaration)(es2panda_Context *context, es2panda_AstNode *original,
 *                                               es2panda_AstNode *def);
 *   es2panda_AstNode *(*ClassDeclarationDefinition)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ClassDeclarationDefinitionConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*ClassDeclarationDecoratorsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                         size_t *returnTypeLen);
 *   es2panda_AstNode *(*CreateContinueStatement)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateContinueStatement)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateContinueStatement1)(es2panda_Context *context, es2panda_AstNode *ident);
 *   es2panda_AstNode *(*UpdateContinueStatement1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                 es2panda_AstNode *ident);
 *   const es2panda_AstNode *(*ContinueStatementIdentConst)(es2panda_Context *context,
 *                                                          es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ContinueStatementIdent)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ContinueStatementTargetConst)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *   void (*ContinueStatementSetTarget)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                      es2panda_AstNode *target);
 *   es2panda_AstNode *(*CreateDebuggerStatement)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateDebuggerStatement)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateDoWhileStatement)(es2panda_Context *context, es2panda_AstNode *body,
 *                                               es2panda_AstNode *test);
 *   es2panda_AstNode *(*UpdateDoWhileStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                               es2panda_AstNode *body, es2panda_AstNode *test);
 *   const es2panda_AstNode *(*DoWhileStatementBodyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*DoWhileStatementBody)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*DoWhileStatementTestConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*DoWhileStatementTest)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateEmptyStatement)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateEmptyStatement)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateExpressionStatement)(es2panda_Context *context, es2panda_AstNode *expr);
 *   es2panda_AstNode *(*UpdateExpressionStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                  es2panda_AstNode *expr);
 *   const es2panda_AstNode *(*ExpressionStatementGetExpressionConst)(es2panda_Context *context,
 *                                                                    es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ExpressionStatementGetExpression)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateForInStatement)(es2panda_Context *context, es2panda_AstNode *left,
 *                                             es2panda_AstNode *right, es2panda_AstNode *body);
 *   es2panda_AstNode *(*UpdateForInStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                             es2panda_AstNode *left, es2panda_AstNode *right, es2panda_AstNode *body);
 *   es2panda_AstNode *(*ForInStatementLeft)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForInStatementLeftConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ForInStatementRight)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForInStatementRightConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ForInStatementBody)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForInStatementBodyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateForOfStatement)(es2panda_Context *context, es2panda_AstNode *left,
 *                                             es2panda_AstNode *right, es2panda_AstNode *body, bool isAwait);
 *   es2panda_AstNode *(*UpdateForOfStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                             es2panda_AstNode *left, es2panda_AstNode *right, es2panda_AstNode *body,
 *                                             bool isAwait);
 *   es2panda_AstNode *(*ForOfStatementLeft)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForOfStatementLeftConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ForOfStatementRight)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForOfStatementRightConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ForOfStatementBody)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForOfStatementBodyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*ForOfStatementIsAwaitConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateForUpdateStatement)(es2panda_Context *context, es2panda_AstNode *init,
 *                                                 es2panda_AstNode *test, es2panda_AstNode *update,
 *                                                 es2panda_AstNode *body);
 *   es2panda_AstNode *(*UpdateForUpdateStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                 es2panda_AstNode *init, es2panda_AstNode *test,
 *                                                 es2panda_AstNode *update, es2panda_AstNode *body);
 *   es2panda_AstNode *(*ForUpdateStatementInit)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForUpdateStatementInitConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ForUpdateStatementTest)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForUpdateStatementTestConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ForUpdateStatementUpdate)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForUpdateStatementUpdateConst)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ForUpdateStatementBody)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ForUpdateStatementBodyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateFunctionDeclaration)(es2panda_Context *context, es2panda_AstNode *func,
 *                                                  es2panda_AstNode **annotations, size_t annotationsLen,
 *                                                  bool isAnonymous);
 *   es2panda_AstNode *(*UpdateFunctionDeclaration)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                  es2panda_AstNode *func, es2panda_AstNode **annotations,
 *                                                  size_t annotationsLen, bool isAnonymous);
 *   es2panda_AstNode *(*CreateFunctionDeclaration1)(es2panda_Context *context, es2panda_AstNode *func,
 *                                                   bool isAnonymous);
 *   es2panda_AstNode *(*UpdateFunctionDeclaration1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                   es2panda_AstNode *func, bool isAnonymous);
 *   es2panda_AstNode *(*FunctionDeclarationFunction)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*FunctionDeclarationIsAnonymousConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*FunctionDeclarationFunctionConst)(es2panda_Context *context,
 *                                                               es2panda_AstNode *classInstance);
 *   es2panda_AstNode **FunctionDeclarationAnnotations(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                     size_t *returnTypeLen);
 *   es2panda_AstNode **FunctionDeclarationAnnotationsConst(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                          size_t *returnTypeLen);
 *   void FunctionDeclarationSetAnnotations(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                          es2panda_AstNode **annotations, size_t annotationsLen);
 *   es2panda_AstNode *(*CreateIfStatement)(es2panda_Context *context, es2panda_AstNode *test,
 *                                          es2panda_AstNode *consequent, es2panda_AstNode *alternate);
 *   es2panda_AstNode *(*UpdateIfStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                          es2panda_AstNode *test, es2panda_AstNode *consequent,
 *                                          es2panda_AstNode *alternate);
 *   const es2panda_AstNode *(*IfStatementTestConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*IfStatementTest)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*IfStatementConsequentConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*IfStatementConsequent)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*IfStatementAlternate)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*IfStatementAlternateConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateLabelledStatement)(es2panda_Context *context, es2panda_AstNode *ident,
 *                                                es2panda_AstNode *body);
 *   es2panda_AstNode *(*UpdateLabelledStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                es2panda_AstNode *ident, es2panda_AstNode *body);
 *   const es2panda_AstNode *(*LabelledStatementBodyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*LabelledStatementIdentConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*LabelledStatementIdent)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*LabelledStatementGetReferencedStatementConst)(es2panda_Context *context,
 *                                                                           es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateReturnStatement)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateReturnStatement)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateReturnStatement1)(es2panda_Context *context, es2panda_AstNode *argument);
 *   es2panda_AstNode *(*UpdateReturnStatement1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                               es2panda_AstNode *argument);
 *   es2panda_AstNode *(*ReturnStatementArgument)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ReturnStatementArgumentConst)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *   es2panda_Type *(*ReturnStatementReturnType)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_Type *(*ReturnStatementReturnTypeConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*ReturnStatementSetArgument)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                      es2panda_AstNode *arg);
 *   es2panda_AstNode *(*CreateSwitchCaseStatement)(es2panda_Context *context, es2panda_AstNode *test,
 *                                                  es2panda_AstNode **consequent, size_t consequentLen);
 *   es2panda_AstNode *(*UpdateSwitchCaseStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                  es2panda_AstNode *test, es2panda_AstNode **consequent,
 *                                                  size_t consequentLen);
 *   es2panda_AstNode *(*SwitchCaseStatementTest)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*SwitchCaseStatementTestConst)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*SwitchCaseStatementConsequentConst)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *   void (*SwitchCaseStatementCheckAndTestCase)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                               es2panda_Type *comparedExprType, es2panda_Type *unboxedDiscType,
 *                                               es2panda_AstNode *node, bool isDefaultCase);
 *   es2panda_AstNode *(*CreateSwitchStatement)(es2panda_Context *context, es2panda_AstNode *discriminant,
 *                                              es2panda_AstNode **cases, size_t casesLen);
 *   es2panda_AstNode *(*UpdateSwitchStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *discriminant, es2panda_AstNode **cases,
 *                                              size_t casesLen);
 *   const es2panda_AstNode *(*SwitchStatementDiscriminantConst)(es2panda_Context *context,
 *                                                               es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*SwitchStatementDiscriminant)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*SwitchStatementCasesConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                   size_t *returnTypeLen);
 *   es2panda_AstNode **(*SwitchStatementCases)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                              size_t *returnTypeLen);
 *   void (*SwitchStatementSetScope)(es2panda_Context *context, es2panda_AstNode *classInstance, es2panda_Scope *scope);
 *   es2panda_AstNode *(*CreateThrowStatement)(es2panda_Context *context, es2panda_AstNode *argument);
 *   es2panda_AstNode *(*UpdateThrowStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                             es2panda_AstNode *argument);
 *   const es2panda_AstNode *(*ThrowStatementArgumentConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateTryStatement)(es2panda_Context *context, es2panda_AstNode *block,
 *                                           es2panda_AstNode **catchClauses, size_t catchClausesLen,
 *                                           es2panda_AstNode *finalizer,
 *                                           es2panda_LabelPair **finalizerInsertionsLabelPair,
 *                                           size_t finalizerInsertionsLabelPairLen,
 *                                           es2panda_AstNode **finalizerInsertionsStatement,
 *                                           size_t finalizerInsertionsStatementLen);
 *   es2panda_AstNode *(*UpdateTryStatement)(es2panda_Context *context, es2panda_AstNode *original,
 *                                           es2panda_AstNode *block, es2panda_AstNode **catchClauses,
 *                                           size_t catchClausesLen, es2panda_AstNode *finalizer,
 *                                           es2panda_LabelPair **finalizerInsertionsLabelPair,
 *                                           size_t finalizerInsertionsLabelPairLen,
 *                                           es2panda_AstNode **finalizerInsertionsStatement,
 *                                           size_t finalizerInsertionsStatementLen);
 *   es2panda_AstNode *(*TryStatementFinallyBlockConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TryStatementBlockConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_LabelPair *(*TryStatementAddFinalizerInsertion)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance,
 *                                                            es2panda_LabelPair *insertion,
 *                                                            es2panda_AstNode *insertionStmt,
 *                                                            const es2panda_AstNode **returnTypeSecond);
 *   bool (*TryStatementHasFinalizerConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*TryStatementHasDefaultCatchClauseConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*TryStatementCatchClausesConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                       size_t *returnTypeLen);
 *   bool (*TryStatementFinallyCanCompleteNormallyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*TryStatementSetFinallyCanCompleteNormally)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                     bool finallyCanCompleteNormally);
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
 *  Test the AssertStatement scene contents
 */
static bool AssertStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *value = impl->CreateIdentifier1(context, const_cast<char *>("x"));
    es2panda_AstNode *zero = impl->CreateNumberLiteral1(context, 0);
    es2panda_AstNode *testBinary =
        impl->CreateBinaryExpression(context, value, zero, Es2pandaTokenType::TOKEN_TYPE_KEYW_GET);
    es2panda_AstNode *message = impl->CreateStringLiteral1(context, const_cast<char *>("x must be positive"));
    es2panda_AstNode *assertStmt = impl->CreateAssertStatement(context, testBinary, message);
    if (!impl->IsAssertStatement(assertStmt)) {
        return false;
    }

    const es2panda_AstNode *testConst = impl->AssertStatementTestConst(context, assertStmt);
    PointerIsNullReturnFalse(testConst);

    es2panda_AstNode *test = impl->AssertStatementTest(context, assertStmt);
    PointerIsNullReturnFalse(test);

    const es2panda_AstNode *secondConst = impl->AssertStatementSecondConst(context, assertStmt);
    PointerIsNullReturnFalse(secondConst);
    return true;
}

/*
 *  Test the BlockStatement scene contents
 */
static bool BlockStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *xIdent = impl->CreateIdentifier1(context, const_cast<char *>("x"));
    es2panda_AstNode *xInit = impl->CreateNumberLiteral1(context, 5);
    es2panda_AstNode *xDeclarator = impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_CONST, xIdent, xInit);

    es2panda_AstNode *yIdent = impl->CreateIdentifier1(context, const_cast<char *>("y"));
    es2panda_AstNode *yInit = impl->CreateNumberLiteral1(context, 10);
    es2panda_AstNode *yDeclarator = impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_CONST, yIdent, yInit);

    es2panda_AstNode *declarators[] = {xDeclarator, yDeclarator};
    size_t declaratorsLen = sizeof(declarators) / sizeof(declarators[0]);
    es2panda_AstNode *varDecl = impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, declarators, declaratorsLen);

    es2panda_AstNode *updateExpr =
        impl->CreateUpdateExpression(context, impl->CreateIdentifier1(context, const_cast<char *>("count")),
                                     Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_PLUS, false);
    es2panda_AstNode *returnStmt =
        impl->CreateReturnStatement1(context, impl->CreateIdentifier1(context, const_cast<char *>("count")));
    es2panda_AstNode *statements[] = {varDecl, updateExpr, returnStmt};
    size_t statementsLen = sizeof(statements) / sizeof(statements[0]);

    es2panda_AstNode *block = impl->CreateBlockStatement(context, statements, statementsLen);
    if (!impl->IsBlockStatement(block)) {
        return false;
    }
    es2panda_AstNode *updateBlock = impl->UpdateBlockStatement(context, block, statements, statementsLen);
    PointerIsNullReturnFalse(updateBlock);

    impl->BlockStatementSetScope(context, block, nullptr);
    impl->BlockStatementSetStatements(context, block, statements, statementsLen);
    impl->BlockStatementAddTrailingBlock(context, block, returnStmt, nullptr);
    es2panda_AstNode **blockStatements = impl->BlockStatementStatements(context, block, &statementsLen);
    PointerIsNullReturnFalse(blockStatements);
    es2panda_AstNode **blockStatementsConst = impl->BlockStatementStatementsConst(context, block, &statementsLen);
    PointerIsNullReturnFalse(blockStatementsConst);
    return true;
}

/*
 *  Test the BreakStatement scene contents
 */
static bool BreakStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *breakStatement = impl->CreateBreakStatement(context);
    es2panda_AstNode *updateBreak = impl->UpdateBreakStatement(context, breakStatement);
    PointerIsNullReturnFalse(updateBreak);
    if (!impl->IsBreakStatement(breakStatement)) {
        return false;
    }

    es2panda_AstNode *label = impl->CreateIdentifier1(context, const_cast<char *>("label"));
    es2panda_AstNode *newLabel = impl->CreateIdentifier1(context, const_cast<char *>("newLabel"));
    es2panda_AstNode *breakStatement1 = impl->CreateBreakStatement1(context, label);
    std::cout << impl->AstNodeDumpJSONConst(context, breakStatement1) << std::endl;
    es2panda_AstNode *updateBreak1 = impl->UpdateBreakStatement1(context, breakStatement1, newLabel);

    impl->BreakStatementSetTarget(context, updateBreak1, label);
    es2panda_AstNode *ident = impl->BreakStatementIdent(context, updateBreak1);
    PointerIsNullReturnFalse(ident);
    const es2panda_AstNode *identConst = impl->BreakStatementIdentConst(context, updateBreak1);
    PointerIsNullReturnFalse(identConst);
    const es2panda_AstNode *targetConst = impl->BreakStatementTargetConst(context, updateBreak1);
    PointerIsNullReturnFalse(targetConst);
    return true;
}

/*
 *  Test the ClassDeclaration scene contents
 */
static bool ClassDeclarationHandle(es2panda_Context *context)
{
    es2panda_AstNode *identifier = impl->CreateIdentifier1(context, const_cast<char *>("className"));
    es2panda_AstNode *newIdentifier = impl->CreateIdentifier1(context, const_cast<char *>("newClassName"));
    es2panda_AstNode *classDefinition = impl->CreateClassDefinition1(
        context, identifier, nullptr, 0, Es2pandaClassDefinitionModifiers::CLASS_DEFINITION_MODIFIERS_CLASS_DECL,
        Es2pandaModifierFlags::MODIFIER_FLAGS_FINAL);
    es2panda_AstNode *classDeclaration = impl->CreateClassDeclaration(context, classDefinition);
    if (!impl->IsClassDeclaration(classDeclaration)) {
        return false;
    }

    es2panda_AstNode *updateClass = impl->UpdateClassDeclaration(context, classDefinition, newIdentifier);
    PointerIsNullReturnFalse(updateClass);

    es2panda_AstNode *definition = impl->ClassDeclarationDefinition(context, identifier);
    PointerIsNullReturnFalse(definition);

    const es2panda_AstNode *definitionConst = impl->ClassDeclarationDefinitionConst(context, classDefinition);
    PointerIsNullReturnFalse(definitionConst);

    size_t returnTypeLen = 0;
    es2panda_AstNode **decoratorsConst =
        impl->ClassDeclarationDecoratorsConst(context, classDefinition, &returnTypeLen);
    PointerIsNullReturnFalse(decoratorsConst);
    return true;
}

/*
 *  Test the ContinueStatement scene contents
 */
static bool ContinueStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *continueStatement = impl->CreateContinueStatement(context);
    es2panda_AstNode *updateContinue = impl->UpdateContinueStatement(context, continueStatement);
    PointerIsNullReturnFalse(updateContinue);
    if (!impl->IsContinueStatement(continueStatement)) {
        return false;
    }

    es2panda_AstNode *identifier = impl->CreateIdentifier1(context, const_cast<char *>("outer"));
    es2panda_AstNode *identifierNew = impl->CreateIdentifier1(context, const_cast<char *>("outerNew"));
    es2panda_AstNode *continueStatement1 = impl->CreateContinueStatement1(context, identifier);
    es2panda_AstNode *UpdateContinueNew = impl->UpdateContinueStatement1(context, continueStatement1, identifierNew);
    PointerIsNullReturnFalse(UpdateContinueNew);

    impl->ContinueStatementSetTarget(context, continueStatement1, identifier);
    const es2panda_AstNode *targetConst = impl->ContinueStatementTargetConst(context, continueStatement1);
    PointerIsNullReturnFalse(targetConst);
    const es2panda_AstNode *statementIdentConst = impl->ContinueStatementIdentConst(context, continueStatement1);
    PointerIsNullReturnFalse(statementIdentConst);
    es2panda_AstNode *statementIdent = impl->ContinueStatementIdent(context, continueStatement1);
    PointerIsNullReturnFalse(statementIdent);
    return true;
}

/*
 *  Test the DebuggerStatement scene contents
 */
static bool DebuggerStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *debugger = impl->CreateDebuggerStatement(context);
    if (!impl->IsDebuggerStatement(debugger)) {
        return false;
    }
    es2panda_AstNode *updateDebugger = impl->UpdateDebuggerStatement(context, debugger);
    PointerIsNullReturnFalse(updateDebugger);
    return true;
}

/*
 *  Test the DoWhileStatement scene contents
 */
static bool DoWhileStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *identifier = impl->CreateIdentifier1(context, const_cast<char *>("foo"));
    es2panda_AstNode *identifier1 = impl->CreateIdentifier1(context, const_cast<char *>("newFoo"));
    es2panda_AstNode *identifier2 = impl->CreateIdentifier1(context, const_cast<char *>("shouldContinue"));
    es2panda_AstNode *identifier3 = impl->CreateIdentifier1(context, const_cast<char *>("newShouldContinue"));
    es2panda_AstNode *arg1 = impl->CreateNumberLiteral1(context, 1);
    es2panda_AstNode *arg2 = impl->CreateStringLiteral1(context, const_cast<char *>("bar"));
    es2panda_AstNode *statements[] = {arg1, arg2};
    size_t argumentsLen = 2;
    es2panda_AstNode *callExpr =
        impl->CreateCallExpression(context, identifier, statements, argumentsLen, nullptr, false, false);
    es2panda_AstNode *body = impl->CreateExpressionStatement(context, callExpr);
    es2panda_AstNode *newCallExpr =
        impl->CreateCallExpression(context, identifier1, statements, argumentsLen, nullptr, false, false);
    es2panda_AstNode *newBody = impl->CreateExpressionStatement(context, newCallExpr);

    es2panda_AstNode *test = impl->CreateCallExpression(context, identifier2, nullptr, 0, nullptr, false, false);
    es2panda_AstNode *newTest = impl->CreateCallExpression(context, identifier3, nullptr, 0, nullptr, false, false);
    es2panda_AstNode *doWhile = impl->CreateDoWhileStatement(context, body, test);
    if (!impl->IsDoWhileStatement(doWhile)) {
        return false;
    }

    es2panda_AstNode *updateDoWhile = impl->UpdateDoWhileStatement(context, doWhile, newBody, newTest);
    PointerIsNullReturnFalse(updateDoWhile);
    const es2panda_AstNode *bodyConst = impl->DoWhileStatementBodyConst(context, doWhile);
    PointerIsNullReturnFalse(bodyConst);
    es2panda_AstNode *doWhilebody = impl->DoWhileStatementBody(context, doWhile);
    PointerIsNullReturnFalse(doWhilebody);
    const es2panda_AstNode *testConst = impl->DoWhileStatementTestConst(context, doWhile);
    PointerIsNullReturnFalse(testConst);
    es2panda_AstNode *doWhiletest = impl->DoWhileStatementTest(context, doWhile);
    PointerIsNullReturnFalse(doWhiletest);
    return true;
}

/*
 *  Test the EmptyStatement scene contents
 */
static bool EmptyStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *empty = impl->CreateEmptyStatement(context);
    if (!impl->IsEmptyStatement(empty)) {
        return false;
    }
    es2panda_AstNode *updateEmpty = impl->UpdateEmptyStatement(context, empty);
    PointerIsNullReturnFalse(updateEmpty);
    return true;
}

/*
 *  Test the ExpressionStatement scene contents
 */
static bool ExpressionStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *funcName = impl->CreateIdentifier1(context, const_cast<char *>("print"));
    es2panda_AstNode *newFuncName = impl->CreateIdentifier1(context, const_cast<char *>("newPrint"));
    es2panda_AstNode *arg1 = impl->CreateNumberLiteral1(context, 1);
    es2panda_AstNode *arg2 = impl->CreateStringLiteral1(context, const_cast<char *>("Done"));
    es2panda_AstNode *statements[] = {arg1, arg2};
    es2panda_AstNode *newArg1 = impl->CreateNumberLiteral1(context, 2);
    es2panda_AstNode *newArg2 = impl->CreateStringLiteral1(context, const_cast<char *>("newDone"));
    es2panda_AstNode *newStatements[] = {newArg1, newArg2};
    size_t argumentsLen = 2;
    es2panda_AstNode *callExpr =
        impl->CreateCallExpression(context, funcName, statements, argumentsLen, nullptr, false, false);
    es2panda_AstNode *newCallExpr =
        impl->CreateCallExpression(context, newFuncName, newStatements, argumentsLen, nullptr, false, false);
    es2panda_AstNode *exprStmt = impl->CreateExpressionStatement(context, callExpr);
    if (!impl->IsExpressionStatement(exprStmt)) {
        return false;
    }

    es2panda_AstNode *updateExprStmt = impl->UpdateExpressionStatement(context, exprStmt, newCallExpr);
    PointerIsNullReturnFalse(updateExprStmt);

    const es2panda_AstNode *expressionConst = impl->ExpressionStatementGetExpressionConst(context, exprStmt);
    PointerIsNullReturnFalse(expressionConst);
    es2panda_AstNode *expression = impl->ExpressionStatementGetExpression(context, exprStmt);
    PointerIsNullReturnFalse(expression);
    return true;
}

/*
 *  Test the ForInStatement scene contents
 */
static bool ForInStatement(es2panda_Context *context, es2panda_AstNode *forIn)
{
    es2panda_AstNode *forInLeft = impl->ForInStatementLeft(context, forIn);
    PointerIsNullReturnFalse(forInLeft);

    const es2panda_AstNode *forInLeftconst = impl->ForInStatementLeftConst(context, forIn);
    PointerIsNullReturnFalse(forInLeftconst);

    es2panda_AstNode *forInRight = impl->ForInStatementRight(context, forIn);
    PointerIsNullReturnFalse(forInRight);

    const es2panda_AstNode *forInRightConst = impl->ForInStatementRightConst(context, forIn);
    PointerIsNullReturnFalse(forInRightConst);

    es2panda_AstNode *forInBody = impl->ForInStatementBody(context, forIn);
    PointerIsNullReturnFalse(forInBody);

    const es2panda_AstNode *forInBodyConst = impl->ForInStatementBodyConst(context, forIn);
    PointerIsNullReturnFalse(forInBodyConst);
    return true;
}

/*
 *  Test the ForInStatement scene contents
 */
static bool ForInStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *xIdent = impl->CreateIdentifier1(context, const_cast<char *>("x"));
    es2panda_AstNode *xInit = impl->CreateNumberLiteral1(context, 5);
    es2panda_AstNode *xDeclarator = impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_CONST, xIdent, xInit);

    es2panda_AstNode *yIdent = impl->CreateIdentifier1(context, const_cast<char *>("y"));
    es2panda_AstNode *yInit = impl->CreateNumberLiteral1(context, 10);
    es2panda_AstNode *yDeclarator = impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_CONST, yIdent, yInit);

    es2panda_AstNode *declarators[] = {xDeclarator, yDeclarator};
    size_t declaratorsLen = sizeof(declarators) / sizeof(declarators[0]);
    es2panda_AstNode *keyDecl = impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, declarators, declaratorsLen);

    es2panda_AstNode *updateExpr =
        impl->CreateUpdateExpression(context, impl->CreateIdentifier1(context, const_cast<char *>("count")),
                                     Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_PLUS, false);
    es2panda_AstNode *returnStmt =
        impl->CreateReturnStatement1(context, impl->CreateIdentifier1(context, const_cast<char *>("count")));
    es2panda_AstNode *statements[] = {keyDecl, updateExpr, returnStmt};
    size_t statementsLen = sizeof(statements) / sizeof(statements[0]);

    es2panda_AstNode *body = impl->CreateBlockStatement(context, statements, statementsLen);
    es2panda_AstNode *obj = impl->CreateIdentifier1(context, const_cast<char *>("obj"));
    es2panda_AstNode *newObj = impl->CreateIdentifier1(context, const_cast<char *>("newObj"));
    es2panda_AstNode *forIn = impl->CreateForInStatement(context, keyDecl, obj, body);
    if (!impl->IsForInStatement(forIn)) {
        return false;
    }

    es2panda_AstNode *updateForIn = impl->UpdateForInStatement(context, forIn, keyDecl, newObj, body);
    PointerIsNullReturnFalse(updateForIn);
    if (!ForInStatement(context, forIn)) {
        return false;
    }
    return true;
}

/*
 *  Test the ForOfStatement scene contents
 */
static bool ForOfStatement(es2panda_Context *context, es2panda_AstNode *forOf, es2panda_AstNode *varDecl,
                           es2panda_AstNode *body)
{
    es2panda_AstNode *newNumber1 = impl->CreateNumberLiteral1(context, 4);
    es2panda_AstNode *newNumber2 = impl->CreateNumberLiteral1(context, 5);
    es2panda_AstNode *newNumber3 = impl->CreateNumberLiteral1(context, 6);
    es2panda_AstNode *newElements[] = {newNumber1, newNumber2, newNumber3};
    size_t len = sizeof(newElements) / sizeof(newElements[0]);
    es2panda_AstNode *newArray = impl->CreateArrayExpression(context, newElements, len);
    es2panda_AstNode *updateForOf = impl->UpdateForOfStatement(context, forOf, varDecl, newArray, body, false);
    PointerIsNullReturnFalse(updateForOf);
    bool isAwait = true;
    bool forOfIsAwait = impl->ForOfStatementIsAwaitConst(context, forOf);
    if (isAwait == forOfIsAwait) {
        return false;
    }
    es2panda_AstNode *forOfLeft = impl->ForOfStatementLeft(context, forOf);
    PointerIsNullReturnFalse(forOfLeft);

    const es2panda_AstNode *forOfLeftconst = impl->ForOfStatementLeftConst(context, forOf);
    PointerIsNullReturnFalse(forOfLeftconst);

    es2panda_AstNode *forOfRight = impl->ForOfStatementRight(context, forOf);
    PointerIsNullReturnFalse(forOfRight);

    const es2panda_AstNode *forOfRightConst = impl->ForOfStatementRightConst(context, forOf);
    PointerIsNullReturnFalse(forOfRightConst);

    es2panda_AstNode *forOfBody = impl->ForOfStatementBody(context, forOf);
    PointerIsNullReturnFalse(forOfBody);

    const es2panda_AstNode *forOfBodyConst = impl->ForOfStatementBodyConst(context, forOf);
    PointerIsNullReturnFalse(forOfBodyConst);
    return true;
}

/*
 *  Test the ForOfStatement scene contents
 */
static bool ForOfStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *xIdent = impl->CreateIdentifier1(context, const_cast<char *>("x"));
    es2panda_AstNode *xInit = impl->CreateNumberLiteral1(context, 5);
    es2panda_AstNode *xDeclarator = impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_CONST, xIdent, xInit);

    es2panda_AstNode *yIdent = impl->CreateIdentifier1(context, const_cast<char *>("y"));
    es2panda_AstNode *yInit = impl->CreateNumberLiteral1(context, 10);
    es2panda_AstNode *yDeclarator = impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_CONST, yIdent, yInit);

    es2panda_AstNode *declarators[] = {xDeclarator, yDeclarator};
    size_t declaratorsLen = sizeof(declarators) / sizeof(declarators[0]);
    es2panda_AstNode *varDecl = impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, declarators, declaratorsLen);

    es2panda_AstNode *updateExpr =
        impl->CreateUpdateExpression(context, impl->CreateIdentifier1(context, const_cast<char *>("count")),
                                     Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_PLUS, false);
    es2panda_AstNode *returnStmt =
        impl->CreateReturnStatement1(context, impl->CreateIdentifier1(context, const_cast<char *>("count")));
    es2panda_AstNode *statements[] = {varDecl, updateExpr, returnStmt};
    size_t statementsLen = sizeof(statements) / sizeof(statements[0]);

    es2panda_AstNode *body = impl->CreateBlockStatement(context, statements, statementsLen);
    es2panda_AstNode *number1 = impl->CreateNumberLiteral1(context, 1);
    es2panda_AstNode *number2 = impl->CreateNumberLiteral1(context, 2);
    es2panda_AstNode *number3 = impl->CreateNumberLiteral1(context, 3);
    es2panda_AstNode *elements[] = {number1, number2, number3};
    size_t len = sizeof(elements) / sizeof(elements[0]);
    es2panda_AstNode *array = impl->CreateArrayExpression(context, elements, len);
    es2panda_AstNode *forOf = impl->CreateForOfStatement(context, varDecl, array, body, false);
    if (!impl->IsForOfStatement(forOf)) {
        return false;
    }

    if (!ForOfStatement(context, forOf, varDecl, body)) {
        return false;
    }
    return true;
}

/*
 *  Test the ForUpdateStatement scene contents
 */
static bool ForUpdateStatement(es2panda_Context *context, es2panda_AstNode *forUpdate, es2panda_AstNode *init,
                               size_t statementsLen)
{
    es2panda_AstNode *neWvalue = impl->CreateIdentifier1(context, const_cast<char *>("j"));
    es2panda_AstNode *neWone = impl->CreateNumberLiteral1(context, 1);
    es2panda_AstNode *newTestBinary =
        impl->CreateBinaryExpression(context, neWvalue, neWone, Es2pandaTokenType::TOKEN_TYPE_KEYW_GET);
    es2panda_AstNode *newUpdateExpr =
        impl->CreateUpdateExpression(context, neWvalue, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_PLUS, false);
    es2panda_AstNode *newReturnStmt = impl->CreateReturnStatement1(context, neWvalue);
    es2panda_AstNode *newStatements[] = {init, newUpdateExpr, newReturnStmt};
    es2panda_AstNode *newBody = impl->CreateBlockStatement(context, newStatements, statementsLen);

    es2panda_AstNode *updateForUpdate =
        impl->UpdateForUpdateStatement(context, forUpdate, init, newTestBinary, newUpdateExpr, newBody);
    PointerIsNullReturnFalse(updateForUpdate);

    es2panda_AstNode *forUpdateInit = impl->ForUpdateStatementInit(context, forUpdate);
    PointerIsNullReturnFalse(forUpdateInit);

    const es2panda_AstNode *forUpdateInitconst = impl->ForUpdateStatementInitConst(context, forUpdate);
    PointerIsNullReturnFalse(forUpdateInitconst);

    es2panda_AstNode *forUpdateTest = impl->ForUpdateStatementTest(context, forUpdate);
    PointerIsNullReturnFalse(forUpdateTest);

    const es2panda_AstNode *forUpdateTestconst = impl->ForUpdateStatementTestConst(context, forUpdate);
    PointerIsNullReturnFalse(forUpdateTestconst);

    es2panda_AstNode *forUpdateUpdate = impl->ForUpdateStatementUpdate(context, forUpdate);
    PointerIsNullReturnFalse(forUpdateUpdate);

    const es2panda_AstNode *forUpdateUpdateConst = impl->ForUpdateStatementUpdateConst(context, forUpdate);
    PointerIsNullReturnFalse(forUpdateUpdateConst);

    es2panda_AstNode *forUpdateBody = impl->ForUpdateStatementBody(context, forUpdate);
    PointerIsNullReturnFalse(forUpdateBody);

    const es2panda_AstNode *forUpdateBodyConst = impl->ForUpdateStatementBodyConst(context, forUpdate);
    PointerIsNullReturnFalse(forUpdateBodyConst);
    return true;
}

/*
 *  Test the ForUpdateStatement scene contents
 */
static bool ForUpdateStatementHandle(es2panda_Context *context)
{
    es2panda_AstNode *value = impl->CreateIdentifier1(context, const_cast<char *>("i"));
    es2panda_AstNode *zero = impl->CreateNumberLiteral1(context, 0);
    es2panda_AstNode *testBinary =
        impl->CreateBinaryExpression(context, value, zero, Es2pandaTokenType::TOKEN_TYPE_KEYW_GET);

    es2panda_AstNode *xIdent = impl->CreateIdentifier1(context, const_cast<char *>("x"));
    es2panda_AstNode *xInit = impl->CreateNumberLiteral1(context, 5);
    es2panda_AstNode *xDeclarator = impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_CONST, xIdent, xInit);

    es2panda_AstNode *yIdent = impl->CreateIdentifier1(context, const_cast<char *>("y"));
    es2panda_AstNode *yInit = impl->CreateNumberLiteral1(context, 10);
    es2panda_AstNode *yDeclarator = impl->CreateVariableDeclarator1(
        context, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_CONST, yIdent, yInit);

    es2panda_AstNode *declarators[] = {xDeclarator, yDeclarator};
    size_t declaratorsLen = sizeof(declarators) / sizeof(declarators[0]);
    es2panda_AstNode *init = impl->CreateVariableDeclaration(
        context, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, declarators, declaratorsLen);

    es2panda_AstNode *updateExpr =
        impl->CreateUpdateExpression(context, value, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_PLUS, false);
    es2panda_AstNode *returnStmt = impl->CreateReturnStatement1(context, value);
    es2panda_AstNode *statements[] = {init, updateExpr, returnStmt};

    size_t statementsLen = sizeof(statements) / sizeof(statements[0]);

    es2panda_AstNode *body = impl->CreateBlockStatement(context, statements, statementsLen);

    es2panda_AstNode *forUpdate = impl->CreateForUpdateStatement(context, init, testBinary, updateExpr, body);
    std::cout << impl->AstNodeDumpJSONConst(context, forUpdate) << std::endl;
    if (!impl->IsForUpdateStatement(forUpdate)) {
        return false;
    }

    if (!ForUpdateStatement(context, forUpdate, init, statementsLen)) {
        return false;
    }
    return true;
}

/*
 *  Test the FunctionDeclaration scene contents
 */
static bool FunctionDeclarationHandle(es2panda_Context *context)
{
    es2panda_AstNode *body = impl->CreateBlockStatement(context, nullptr, 0);
    es2panda_AstNode *scriptFunction = impl->CreateScriptFunction(
        context, body,
        impl->CreateFunctionSignature(context, nullptr, nullptr, 0,
                                      impl->CreateETSPrimitiveType(context, PRIMITIVE_TYPE_VOID), false),
        SCRIPT_FUNCTION_FLAGS_NONE, MODIFIER_FLAGS_NONE);
    impl->AstNodeSetParent(context, body, scriptFunction);
    es2panda_AstNode *ident = impl->CreateIdentifier1(context, const_cast<char *>("foo"));
    impl->ScriptFunctionSetIdent(context, scriptFunction, ident);
    impl->AstNodeSetParent(context, ident, scriptFunction);
    es2panda_AstNode *functionExpression = impl->CreateFunctionExpression(context, scriptFunction);
    es2panda_AstNode *logDecorator =
        impl->CreateAnnotationUsageIr(context, impl->CreateIdentifier1(context, const_cast<char *>("LogCall")));
    es2panda_AstNode *annotations[] = {logDecorator};
    es2panda_AstNode *newLogDecorator =
        impl->CreateAnnotationUsageIr(context, impl->CreateIdentifier1(context, const_cast<char *>("newLogCall")));
    es2panda_AstNode *newAnnotations[] = {newLogDecorator};
    size_t annotationsLen = sizeof(annotations) / sizeof(annotations[0]);

    es2panda_AstNode *funcDecl =
        impl->CreateFunctionDeclaration(context, functionExpression, annotations, annotationsLen, false);
    if (!impl->IsFunctionDeclaration(funcDecl)) {
        return false;
    }

    es2panda_AstNode *updateFuncDecl =
        impl->UpdateFunctionDeclaration(context, funcDecl, functionExpression, newAnnotations, annotationsLen, false);

    bool isAnonymous = false;
    impl->FunctionDeclarationSetAnnotations(context, funcDecl, annotations, annotationsLen);
    es2panda_AstNode *funcDecl1 = impl->CreateFunctionDeclaration1(context, functionExpression, isAnonymous);
    if (impl->FunctionDeclarationIsAnonymousConst(context, funcDecl1)) {
        return false;
    }
    es2panda_AstNode *updateFuncDecl1 =
        impl->UpdateFunctionDeclaration1(context, updateFuncDecl, functionExpression, true);
    PointerIsNullReturnFalse(updateFuncDecl1);

    const es2panda_AstNode *ferror = impl->FunctionDeclarationFunctionConst(context, funcDecl);
    PointerIsNullReturnFalse(ferror);
    es2panda_AstNode **funAnnotations = impl->FunctionDeclarationAnnotations(context, funcDecl, &annotationsLen);
    PointerIsNullReturnFalse(funAnnotations);
    es2panda_AstNode **funAnnotationsConst =
        impl->FunctionDeclarationAnnotationsConst(context, funcDecl, &annotationsLen);
    PointerIsNullReturnFalse(funAnnotationsConst);
    return true;
}

/*
 *  Test the scene entry function
 */
static bool StatementEntrance(es2panda_Context *context)
{
    if (!AssertStatementHandle(context)) {
        return false;
    }

    if (!BlockStatementHandle(context)) {
        return false;
    }

    if (!BreakStatementHandle(context)) {
        return false;
    }

    if (!ClassDeclarationHandle(context)) {
        return false;
    }

    if (!ContinueStatementHandle(context)) {
        return false;
    }

    if (!DebuggerStatementHandle(context)) {
        return false;
    }

    if (!DoWhileStatementHandle(context)) {
        return false;
    }

    if (!EmptyStatementHandle(context)) {
        return false;
    }

    if (!ExpressionStatementHandle(context)) {
        return false;
    }

    if (!ForInStatementHandle(context)) {
        return false;
    }

    if (!ForOfStatementHandle(context)) {
        return false;
    }
    return true;
}

/*
 *  Test the scene entry function
 */
static bool StatementHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }

    if (!StatementEntrance(context)) {
        return false;
    }

    if (!ForUpdateStatementHandle(context)) {
        return false;
    }

    if (!FunctionDeclarationHandle(context)) {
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

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!StatementHandle(context)) {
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
