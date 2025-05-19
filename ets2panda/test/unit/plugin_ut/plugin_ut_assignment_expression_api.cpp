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
 *   AssignmentExpressionConvertibleToAssignmentPattern
 *   AssignmentExpressionConvertibleToAssignmentPatternLeft
 *   AssignmentExpressionConvertibleToAssignmentPatternRight
 *   AssignmentExpressionIsIgnoreConstAssignConst
 *   AssignmentExpressionIsLogicalExtendedConst
 *   AssignmentExpressionLeft
 *   AssignmentExpressionLeftConst
 *   AssignmentExpressionOperatorTypeConst
 *   AssignmentExpressionResult
 *   AssignmentExpressionResultConst
 *   AssignmentExpressionRight
 *   AssignmentExpressionRightConst
 *   AssignmentExpressionSetIgnoreConstAssign
 *   AssignmentExpressionSetLeft
 *   AssignmentExpressionSetOperatorType
 *   AssignmentExpressionSetResult
 *   AssignmentExpressionSetRight
 *   AssignmentExpressionTarget
 *   AssignmentExpressionTargetConst
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateAssignmentExpression
 *   CreateAssignmentExpression1
 *   CreateConfig
 *   CreateContextFromString
 *   CreateExpressionStatement
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsAssignmentExpression
 *   IsFunctionDeclaration
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   UpdateAssignmentExpression
 *   UpdateAssignmentExpression1
 */

static std::string source = R"(
let bbb = 2;
let ccc = 3;
function main() {
    let aaa = 1;
    aaa = 2;
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *assignmentExpr = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *g_ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindAssignmentExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsAssignmentExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindAssignmentExpression);
        return;
    }
    assignmentExpr = ast;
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

es2panda_AstNode *TraverseUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsAssignmentExpression(ast)) {
        es2panda_AstNode *resultLeftValue = g_impl->AssignmentExpressionLeft(g_ctx, ast);
        if (strcmp(g_impl->AstNodeDumpEtsSrcConst(g_ctx, resultLeftValue), "bbb") == 0) {
            es2panda_AstNode *leftUpdate = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("ccc"));
            es2panda_AstNode *rightUpdate = g_impl->CreateNumberLiteral(g_ctx, 10);
            Es2pandaTokenType operatorUpdate = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_EQUAL;
            es2panda_AstNode *updateAssignmentExpr =
                g_impl->UpdateAssignmentExpression(g_ctx, ast, leftUpdate, rightUpdate, operatorUpdate);
            g_impl->AstNodeSetParent(g_ctx, leftUpdate, updateAssignmentExpr);
            g_impl->AstNodeSetParent(g_ctx, rightUpdate, updateAssignmentExpr);
            return updateAssignmentExpr;
        }
    }
    return ast;
}

es2panda_AstNode *AssignmentExpressionCreate1(es2panda_AstNode *ast)
{
    if (g_impl->IsAssignmentExpression(ast)) {
        es2panda_AstNode *resultLeftValue = g_impl->AssignmentExpressionLeft(g_ctx, ast);
        if (strcmp(g_impl->AstNodeDumpEtsSrcConst(g_ctx, resultLeftValue), "aaa") == 0) {
            Es2pandaAstNodeType nodeType = Es2pandaAstNodeType::AST_NODE_TYPE_SUPER_EXPRESSION;
            es2panda_AstNode *left = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("bbb"));
            es2panda_AstNode *right = g_impl->CreateNumberLiteral(g_ctx, 11);
            Es2pandaTokenType operatorType = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_SUBSTITUTION;
            es2panda_AstNode *assignmentExpression1 =
                g_impl->CreateAssignmentExpression1(g_ctx, nodeType, left, right, operatorType);
            g_impl->AstNodeSetParent(g_ctx, left, assignmentExpression1);
            g_impl->AstNodeSetParent(g_ctx, right, assignmentExpression1);
            return assignmentExpression1;
        }
    }
    return ast;
}

es2panda_AstNode *AssignmentExpressionUpdate1(es2panda_AstNode *ast)
{
    if (g_impl->IsAssignmentExpression(ast)) {
        es2panda_AstNode *resultLeftValue = g_impl->AssignmentExpressionLeft(g_ctx, ast);
        if (strcmp(g_impl->AstNodeDumpEtsSrcConst(g_ctx, resultLeftValue), "ccc") == 0) {
            Es2pandaAstNodeType nodeType = Es2pandaAstNodeType::AST_NODE_TYPE_SUPER_EXPRESSION;
            es2panda_AstNode *left = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("ccc"));
            es2panda_AstNode *right = g_impl->CreateNumberLiteral(g_ctx, 20);
            Es2pandaTokenType operatorType = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_SUBSTITUTION;
            es2panda_AstNode *assignmentExpressionUpdate1 =
                g_impl->UpdateAssignmentExpression1(g_ctx, ast, nodeType, left, right, operatorType);
            g_impl->AstNodeSetParent(g_ctx, left, assignmentExpressionUpdate1);
            g_impl->AstNodeSetParent(g_ctx, right, assignmentExpressionUpdate1);
            return assignmentExpressionUpdate1;
        }
    }
    return ast;
}

static bool SetAndGetAssignmentExpressionValue(es2panda_Context *context)
{
    es2panda_AstNode *leftValue = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("bbb"));
    g_impl->AssignmentExpressionSetLeft(context, assignmentExpr, leftValue);
    es2panda_AstNode *rightValue = g_impl->CreateNumberLiteral(g_ctx, 9);
    g_impl->AssignmentExpressionSetRight(context, assignmentExpr, rightValue);
    g_impl->AssignmentExpressionSetResult(context, assignmentExpr, leftValue);
    Es2pandaTokenType operatorValue = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_EQUAL;
    g_impl->AssignmentExpressionSetOperatorType(context, assignmentExpr, operatorValue);
    es2panda_AstNode *resultLeftValue = g_impl->AssignmentExpressionLeft(context, assignmentExpr);
    const es2panda_AstNode *leftConst = g_impl->AssignmentExpressionLeftConst(context, assignmentExpr);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, resultLeftValue), "bbb") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(leftConst)), "bbb") == 0)) {
        return false;
    }
    if ((g_impl->AssignmentExpressionTarget(context, assignmentExpr)) != nullptr ||
        (g_impl->AssignmentExpressionTargetConst(context, assignmentExpr)) != nullptr) {
        return false;
    }
    es2panda_AstNode *resultRightValue = g_impl->AssignmentExpressionRight(context, assignmentExpr);
    const es2panda_AstNode *rightConst = g_impl->AssignmentExpressionRightConst(context, assignmentExpr);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, resultRightValue), "9") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(rightConst)), "9") == 0)) {
        return false;
    }
    es2panda_AstNode *resultValue = g_impl->AssignmentExpressionResult(context, assignmentExpr);
    const es2panda_AstNode *resultConst = g_impl->AssignmentExpressionResultConst(context, assignmentExpr);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, resultValue), "bbb") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(resultConst)), "bbb") == 0)) {
        return false;
    }
    Es2pandaTokenType operatorType = g_impl->AssignmentExpressionOperatorTypeConst(context, assignmentExpr);
    if (operatorType != Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_EQUAL) {
        return false;
    }
    g_impl->AssignmentExpressionSetIgnoreConstAssign(context, assignmentExpr);
    if (!g_impl->AssignmentExpressionIsIgnoreConstAssignConst(context, assignmentExpr) ||
        !g_impl->AssignmentExpressionConvertibleToAssignmentPattern(context, assignmentExpr, false) ||
        !g_impl->AssignmentExpressionConvertibleToAssignmentPatternLeft(context, assignmentExpr, true) ||
        !g_impl->AssignmentExpressionConvertibleToAssignmentPatternRight(context, assignmentExpr) ||
        g_impl->AssignmentExpressionIsLogicalExtendedConst(context, assignmentExpr)) {
        return false;
    }
    return true;
}

/*
 *  Test the create and update assignment expression API.
 *  Create AssignmentExpression with bbb += 8
 *  is changed to ccc += 10
 */
static bool AssignmentExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindAssignmentExpression);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || assignmentExpr == nullptr) {
        return false;
    }
    es2panda_AstNode *left = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("bbb"));
    es2panda_AstNode *right = g_impl->CreateNumberLiteral(g_ctx, 8);
    Es2pandaTokenType operatorType = Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_PLUS_EQUAL;
    es2panda_AstNode *assignmentExpression = g_impl->CreateAssignmentExpression(g_ctx, left, right, operatorType);
    es2panda_AstNode *assignmentStat = g_impl->CreateExpressionStatement(context, assignmentExpression);
    g_impl->AstNodeSetParent(g_ctx, left, assignmentExpression);
    g_impl->AstNodeSetParent(g_ctx, right, assignmentExpression);
    g_impl->AstNodeSetParent(g_ctx, assignmentExpression, assignmentStat);
    auto mainFuncBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    AppendStatementToProgram(context, mainFuncBody, assignmentStat);
    g_impl->AstNodeIterateConst(context, ast, FindAssignmentExpression);
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("bbb += 8;") == std::string::npos) {
        std::cout << "Fail to find create assignmentExpression value." << std::endl;
        return false;
    }
    if (!SetAndGetAssignmentExpressionValue(context)) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseUpdate, const_cast<char *>("TraverseUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("ccc += 10;") == std::string::npos) {
        std::cout << "Fail to find update assignmentExpression value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, AssignmentExpressionCreate1,
                                                const_cast<char *>("AssignmentExpressionCreate1"));
    std::string create1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1.find("ccc += 10;") == std::string::npos) {
        std::cout << "Fail to find create assignmentExpression1 value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, AssignmentExpressionUpdate1,
                                                const_cast<char *>("AssignmentExpressionUpdate1"));
    std::string update1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update1.find("ccc = 20;") == std::string::npos) {
        std::cout << "Fail to find update assignmentExpression1 value." << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, AssignmentExpressionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}

// NOLINTEND
