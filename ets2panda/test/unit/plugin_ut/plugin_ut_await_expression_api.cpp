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
 *   AstDumperModifierToString
 *   AstDumperStrConst
 *   AstDumperTypeOperatorToString
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeScopeConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   AwaitExpressionArgumentConst
 *   CatchClauseBody
 *   CatchClauseBodyConst
 *   CatchClauseIsDefaultCatchClauseConst
 *   CatchClauseParam
 *   CatchClauseParamConst
 *   CatchClauseSetScope
 *   CreateAstDumper
 *   CreateAwaitExpression
 *   CreateBlockStatement
 *   CreateCatchClause
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateIdentifier2
 *   DestroyConfig
 *   ETSParameterExpressionSetIdent
 *   ETSParameterExpressionTypeAnnotation
 *   IsAwaitExpression
 *   IsCatchClause
 *   IsETSParameterExpression
 *   UpdateAwaitExpression
 *   UpdateCatchClause
 */

static std::string source = R"(
function foo(p: Promise<number>): void {
    let result: number = await p;
}

function TestFunc(): void {
    try {
    } catch (e) {
        console.log(e);
    }
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *awaitExpr = nullptr;
static es2panda_AstNode *parExpr = nullptr;
static es2panda_AstNode *catchClause = nullptr;

static void FindAwaitExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsAwaitExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindAwaitExpression);
        return;
    }
    awaitExpr = ast;
}

static void FindParameterExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsETSParameterExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindParameterExpression);
        return;
    }
    parExpr = ast;
}

static void FindCatchClause(es2panda_AstNode *ast)
{
    if (!g_impl->IsCatchClause(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindCatchClause);
        return;
    }
    catchClause = ast;
}

es2panda_AstNode *TraverseAwaitExpressionCreate(es2panda_AstNode *ast)
{
    es2panda_AstNode *type = g_impl->ETSParameterExpressionTypeAnnotation(g_ctx, parExpr);
    es2panda_AstNode *ident = g_impl->CreateIdentifier2(g_ctx, const_cast<char *>("x"), type);
    g_impl->ETSParameterExpressionSetIdent(g_ctx, parExpr, ident);
    if (g_impl->IsAwaitExpression(ast)) {
        es2panda_AstNode *argument = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("x"));
        es2panda_AstNode *awaitExpression = g_impl->CreateAwaitExpression(g_ctx, argument);
        g_impl->AstNodeSetParent(g_ctx, argument, awaitExpression);
        return awaitExpression;
    }
    return ast;
}

es2panda_AstNode *TraverseAwaitExpressionUpdate(es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindParameterExpression);
    es2panda_AstNode *type = g_impl->ETSParameterExpressionTypeAnnotation(g_ctx, parExpr);
    es2panda_AstNode *ident = g_impl->CreateIdentifier2(g_ctx, const_cast<char *>("y"), type);
    g_impl->ETSParameterExpressionSetIdent(g_ctx, parExpr, ident);
    if (g_impl->IsAwaitExpression(ast)) {
        es2panda_AstNode *argument = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("y"));
        es2panda_AstNode *updateAwaitExpr = g_impl->UpdateAwaitExpression(g_ctx, ast, argument);
        g_impl->AstNodeSetParent(g_ctx, argument, updateAwaitExpr);
        return updateAwaitExpr;
    }
    return ast;
}

es2panda_AstNode *TraverseCatchClauseCreate(es2panda_AstNode *ast)
{
    if (g_impl->IsCatchClause(ast)) {
        es2panda_AstNode *param = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("x"));
        es2panda_AstNode *body = g_impl->CreateBlockStatement(g_ctx, nullptr, 0);
        es2panda_AstNode *newCatchClause = g_impl->CreateCatchClause(g_ctx, param, body);
        g_impl->AstNodeSetParent(g_ctx, param, newCatchClause);
        g_impl->AstNodeSetParent(g_ctx, body, newCatchClause);
        return newCatchClause;
    }
    return ast;
}

es2panda_AstNode *TraverseCatchClauseUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsCatchClause(ast)) {
        es2panda_AstNode *param = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("y"));
        es2panda_AstNode *body = g_impl->CreateBlockStatement(g_ctx, nullptr, 0);
        es2panda_AstNode *updateCatchClause = g_impl->UpdateCatchClause(g_ctx, ast, param, body);
        g_impl->AstNodeSetParent(g_ctx, param, updateCatchClause);
        g_impl->AstNodeSetParent(g_ctx, body, updateCatchClause);
        return updateCatchClause;
    }
    return ast;
}

/*
 *  Test case for ClassElement API.
 */
static bool AstDumperHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstDumper *dumper = g_impl->CreateAstDumper(context, ast, const_cast<char *>(source.data()));
    if (dumper == nullptr) {
        std::cout << "Fail to create AstDumper." << std::endl;
        return false;
    }
    const char *modifierStr = g_impl->AstDumperModifierToString(context, dumper, MODIFIER_FLAGS_ALL);
    if (!(strcmp(modifierStr, "internal") == 0)) {
        std::cout << "Fail to string." << std::endl;
        return false;
    }
    const char *typeOperatorStr = g_impl->AstDumperTypeOperatorToString(context, dumper, TS_OPERATOR_TYPE_READONLY);
    if (!(strcmp(typeOperatorStr, "readonly") == 0)) {
        std::cout << "Fail to string." << std::endl;
        return false;
    }
    char *str = g_impl->AstDumperStrConst(context, dumper);
    if (std::string(str).find("a") == std::string::npos) {
        std::cout << "Fail to find string." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the create and update of await expression.
 *  Create await expression with await x
 *  Update await is changed to await y
 */
static bool AwaitExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindAwaitExpression);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindParameterExpression);
    if (awaitExpr == nullptr || parExpr == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseAwaitExpressionCreate,
                                                const_cast<char *>("TraverseAwaitExpressionCreate"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("await x") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindAwaitExpression);
    const es2panda_AstNode *argument = g_impl->AwaitExpressionArgumentConst(g_ctx, awaitExpr);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(argument)), "x") == 0)) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseAwaitExpressionUpdate,
                                                const_cast<char *>("TraverseAwaitExpressionUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("await y") == std::string::npos) {
        return false;
    }
    return true;
}

static bool GetCatchClauseValue(es2panda_Context *context)
{
    es2panda_AstNode *param = g_impl->CatchClauseParam(context, catchClause);
    const es2panda_AstNode *paramConst = g_impl->CatchClauseParamConst(context, catchClause);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, param), "e") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(paramConst)), "e") == 0)) {
        return false;
    }
    es2panda_Scope *scope = g_impl->AstNodeScopeConst(g_ctx, catchClause);
    g_impl->CatchClauseSetScope(context, catchClause, scope);
    if (!g_impl->CatchClauseIsDefaultCatchClauseConst(context, catchClause)) {
        return false;
    }
    es2panda_AstNode *body = g_impl->CatchClauseBody(context, catchClause);
    const es2panda_AstNode *bodyConst = g_impl->CatchClauseBodyConst(context, catchClause);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, body), "console.log(e);") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(bodyConst)),
                 "console.log(e);") == 0)) {
        return false;
    }
    return true;
}

/*
 *  Test the create and update of catch clause.
 *  Create catch clause with catch (x)
 *  Update catch clause is changed to catch (y)
 */
static bool CatchClauseHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindCatchClause);
    if (catchClause == nullptr) {
        return false;
    }
    if (!GetCatchClauseValue(context)) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseCatchClauseCreate,
                                                const_cast<char *>("TraverseCatchClauseCreate"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("catch (x) {") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseCatchClauseUpdate,
                                                const_cast<char *>("TraverseCatchClauseUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("catch (y) {") == std::string::npos) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!AwaitExpressionHandle(context, ast)) {
        return false;
    }
    if (!AstDumperHandle(context, ast)) {
        return false;
    }
    if (!CatchClauseHandle(context, ast)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, Handle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
