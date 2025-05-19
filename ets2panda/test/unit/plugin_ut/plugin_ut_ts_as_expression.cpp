/* *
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
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeSetParent
 * AstNodeTransformChildrenRecursively
 * CallExpressionArguments
 * CallExpressionCallee
 * ContextProgram
 * CreateConfig
 * CreateContextFromString
 * CreateETSTypeReference
 * CreateETSTypeReferencePart
 * CreateIdentifier1
 * CreateTSAsExpression
 * DestroyConfig
 * ExpressionStatementGetExpression
 * IdentifierName
 * IsExpressionStatement
 * IsTSAsExpression
 * MemberExpressionObject
 * ProgramAst
 * TSAsExpressionExpr
 * TSAsExpressionExprConst
 * TSAsExpressionIsConstConst
 * TSAsExpressionSetExpr
 * TSAsExpressionSetUncheckedCast
 * UpdateCallExpression
 * UpdateExpressionStatement
 * UpdateTSAsExpression
 */

static std::string source = R"(
    let x: string | number = 34.55666;
    let y: string | number = 34.55666;

    console.log(x as number)
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *g_tsaStatement = nullptr;
static es2panda_Context *g_ctx = nullptr;

static void FindTSAsExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSAsExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSAsExpression);
        return;
    }
    g_tsaStatement = ast;
}

/*
 * Test TSAsExpression CAPIs besides create and update
 */
static bool Check(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    const es2panda_AstNode *constTsaExpr = g_impl->TSAsExpressionExprConst(context, g_tsaStatement);
    if (strcmp(g_impl->IdentifierName(context, const_cast<es2panda_AstNode *>(constTsaExpr)), "x") != 0) {
        return false;
    }

    es2panda_AstNode *nodeTsaExpr = g_impl->TSAsExpressionExpr(context, g_tsaStatement);
    if (strcmp(g_impl->IdentifierName(context, nodeTsaExpr), "x") != 0) {
        return false;
    }

    // "x as number" is changed to "y as number"
    es2panda_AstNode *newExpr = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("y"));
    g_impl->TSAsExpressionSetExpr(context, g_tsaStatement, newExpr);
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find("y as number") == std::string::npos) {
        return false;
    }

    if (g_impl->TSAsExpressionIsConstConst(context, g_tsaStatement)) {
        return false;
    }

    g_impl->TSAsExpressionSetUncheckedCast(context, g_tsaStatement, true);
    if (g_impl->TSAsExpressionIsConstConst(context, g_tsaStatement)) {
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateETSTypeReferencePart(es2panda_AstNode *ast)
{
    if (g_impl->IsExpressionStatement(ast)) {
        es2panda_AstNode *callExpr = g_impl->ExpressionStatementGetExpression(g_ctx, ast);
        es2panda_AstNode *callee = g_impl->CallExpressionCallee(g_ctx, callExpr);
        es2panda_AstNode *object = g_impl->MemberExpressionObject(g_ctx, callee);
        std::string idName(g_impl->IdentifierName(g_ctx, object));
        if (idName != "console") {
            return ast;
        }

        // typeAnnotation
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart(g_ctx, ident, nullptr, nullptr);
        g_impl->AstNodeSetParent(g_ctx, ident, part);
        es2panda_AstNode *refNode = g_impl->CreateETSTypeReference(g_ctx, part);
        g_impl->AstNodeSetParent(g_ctx, part, refNode);

        // TSAsExpression
        es2panda_AstNode *exprId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("x"));
        es2panda_AstNode *newArgument = g_impl->CreateTSAsExpression(g_ctx, exprId, refNode, false);
        g_impl->AstNodeSetParent(g_ctx, refNode, newArgument);
        g_impl->AstNodeSetParent(g_ctx, exprId, newArgument);

        es2panda_AstNode *newArguments[1] = {newArgument};
        es2panda_AstNode *updateCallExpr =
            g_impl->UpdateCallExpression(g_ctx, callExpr, callee, newArguments, 1, nullptr, false, false);
        g_impl->AstNodeSetParent(g_ctx, callee, updateCallExpr);
        g_impl->AstNodeSetParent(g_ctx, newArgument, updateCallExpr);
        es2panda_AstNode *updateExpr = g_impl->UpdateExpressionStatement(g_ctx, ast, updateCallExpr);
        g_impl->AstNodeSetParent(g_ctx, updateCallExpr, updateExpr);
        return updateExpr;
    }
    return ast;
}

/*
 * Test creating TSAsExpression CAPI
 * "y as number" is changed to "x as number"
 */
static bool TestCreateTSAsExpression(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateETSTypeReferencePart,
                                                const_cast<char *>("transformcreateetstypereferencepart"));

    std::string expectedStr("x as number");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to create tsasexpression." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformUpdateTSAsExpressionssion(es2panda_AstNode *ast)
{
    if (g_impl->IsExpressionStatement(ast)) {
        es2panda_AstNode *callExpr = g_impl->ExpressionStatementGetExpression(g_ctx, ast);
        es2panda_AstNode *callee = g_impl->CallExpressionCallee(g_ctx, callExpr);
        es2panda_AstNode *object = g_impl->MemberExpressionObject(g_ctx, callee);
        std::string idName(g_impl->IdentifierName(g_ctx, object));
        if (idName != "console") {
            return ast;
        }

        // typeAnnotation
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart(g_ctx, ident, nullptr, nullptr);
        g_impl->AstNodeSetParent(g_ctx, ident, part);
        es2panda_AstNode *refNode = g_impl->CreateETSTypeReference(g_ctx, part);
        g_impl->AstNodeSetParent(g_ctx, part, refNode);

        // TSAsExpression
        size_t argumentsLen = 0;
        es2panda_AstNode **arguments = g_impl->CallExpressionArguments(g_ctx, callExpr, &argumentsLen);
        es2panda_AstNode *exprId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("y"));
        es2panda_AstNode *newArgument = g_impl->UpdateTSAsExpression(g_ctx, arguments[0], exprId, refNode, false);
        g_impl->AstNodeSetParent(g_ctx, refNode, newArgument);
        g_impl->AstNodeSetParent(g_ctx, exprId, newArgument);

        es2panda_AstNode *newArguments[1] = {newArgument};
        es2panda_AstNode *updateCallExpr =
            g_impl->UpdateCallExpression(g_ctx, callExpr, callee, newArguments, 1, nullptr, false, false);
        g_impl->AstNodeSetParent(g_ctx, callee, updateCallExpr);
        g_impl->AstNodeSetParent(g_ctx, newArgument, updateCallExpr);
        es2panda_AstNode *updateExpr = g_impl->UpdateExpressionStatement(g_ctx, ast, updateCallExpr);
        g_impl->AstNodeSetParent(g_ctx, updateCallExpr, updateExpr);
        return updateExpr;
    }
    return ast;
}

/*
 * Test updating TSAsExpression CAPI
 * "x as number" is changed to "y as number"
 */
static bool TestUpdateTSAsExpression(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateTSAsExpressionssion,
                                                const_cast<char *>("transformupdatetsasexpressionssion"));

    std::string expectedStr("y as number");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update new tsasexpression." << std::endl;
        return false;
    }

    return true;
}

static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSAsExpression);
    if (!ast || !g_tsaStatement) {
        return false;
    }
    g_ctx = context;
    if (!Check(context, ast)) {
        return false;
    }

    if (!TestCreateTSAsExpression(context, ast)) {
        return false;
    }

    if (!TestUpdateTSAsExpression(context, ast)) {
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
        std::cerr << "Fail to execute on AfterParse phase" << std::endl;
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);
    return 0;
}
// NOLINTEND
