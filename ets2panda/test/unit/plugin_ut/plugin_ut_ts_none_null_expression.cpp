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

/*
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   BlockStatementSetStatements
 *   BlockStatementStatements
 *   CallExpressionCallee
 *   CallExpressionSetCallee
 *   ContextProgram
 *   CreateCallExpression
 *   CreateConfig
 *   CreateContextFromString
 *   CreateDoubleType
 *   CreateExpressionStatement
 *   CreateIdentifier1
 *   CreateTSNonNullExpression
 *   DestroyConfig
 *   ExpressionStatementGetExpression
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsCallExpression
 *   IsFunctionDeclaration
 *   IsIdentifier
 *   IsTSNonNullExpression
 *   ProgramAst
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   TSNonNullExpressionExpr
 *   TSNonNullExpressionExprConst
 *   TSNonNullExpressionOriginalTypeConst
 *   TSNonNullExpressionSetOriginalType
 *   TypeIdConst
 *   TypeToStringAsSrcConst
 *   TypeToStringConst
 *   TypeToStringPreciseConst
 *   UpdateTSNonNullExpression
 */

static std::string source = R"(
    function foo() : Object | null {
        return new Object();
    }
    function test() : Object | null {
            return new Object();
    }
    function main() {
        foo()!;
    }
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *g_tsNonNullExpr = nullptr;
static es2panda_Context *g_ctx = nullptr;
es2panda_AstNode *g_parNode = nullptr;
es2panda_Context *g_newCtx = nullptr;

static void changeParent(es2panda_AstNode *child)
{
    g_impl->AstNodeSetParent(g_newCtx, child, g_parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    g_newCtx = context;
    g_parNode = node;
    g_impl->AstNodeIterateConst(context, node, changeParent);
}

static void FindTSNonNullExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSNonNullExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSNonNullExpression);
        return;
    }

    g_tsNonNullExpr = ast;
}

/*
 *   Test TSNonNullExpression CAPIs besides create and update
 */
static bool CheckEx(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_Type *orgExprType = g_impl->TSNonNullExpressionOriginalTypeConst(context, g_tsNonNullExpr);
    es2panda_Type *newType = g_impl->CreateDoubleType(context);
    g_impl->TSNonNullExpressionSetOriginalType(context, g_tsNonNullExpr, newType);
    es2panda_Type *exprType = g_impl->TSNonNullExpressionOriginalTypeConst(context, g_tsNonNullExpr);
    if (exprType == nullptr) {
        std::cout << "Could not get original type." << std::endl;
        return false;
    }

    std::string strExprType = std::string(g_impl->TypeToStringConst(context, exprType));
    if (strExprType != "double") {
        std::cout << "Original type is not double." << std::endl;
        return false;
    }

    uint64_t expectdNum = 38;
    uint64_t id = g_impl->TypeIdConst(context, exprType);
    if (id != expectdNum) {
        std::cerr << "Fail to perform TypeIdConst." << std::endl;
        return false;
    }

    std::string res2(g_impl->TypeToStringAsSrcConst(context, exprType));
    if (res2 != "double") {
        std::cerr << "Fail to perform TypeToStringAsSrcConst." << std::endl;
        return false;
    }

    std::string res3(g_impl->TypeToStringPreciseConst(context, exprType));
    if (res3 != "double") {
        std::cout << "Fail to perform TypeToStringPreciseConst." << std::endl;
        return false;
    }

    g_impl->TSNonNullExpressionSetOriginalType(context, g_tsNonNullExpr, orgExprType);
    // restore original type
    g_impl->AstNodeIterateConst(context, ast, FindTSNonNullExpression);

    return true;
}

/*
 *   Test TSNonNullExpression CAPIs besides create and update
 */
static bool Check(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    const es2panda_AstNode *findExprConst = g_impl->TSNonNullExpressionExprConst(context, g_tsNonNullExpr);
    if (!findExprConst) {
        return false;
    }

    es2panda_AstNode *findExpr = g_impl->TSNonNullExpressionExpr(context, g_tsNonNullExpr);
    if (!g_impl->IsCallExpression(findExpr)) {
        return false;
    }

    auto *callee = g_impl->CallExpressionCallee(context, findExpr);
    if (callee == nullptr || !g_impl->IsIdentifier(g_impl->CallExpressionCallee(context, findExpr))) {
        return false;
    }

    std::string name = g_impl->IdentifierName(context, callee);
    auto *newCallee = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("test"));
    g_impl->CallExpressionSetCallee(context, findExpr, newCallee);
    g_impl->AstNodeIterateConst(context, ast, FindTSNonNullExpression);
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res1.find("test()!;") == std::string::npos) {
        std::cout << "Fail to set new callee." << std::endl;
        return false;
    }

    if (!CheckEx(context, ast)) {
        return false;
    }
    return true;
}

es2panda_AstNode *TransformCreateTSNonNullExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        return ast;
    }

    es2panda_AstNode *scriptFunc = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    es2panda_AstNode *id = g_impl->ScriptFunctionId(g_ctx, scriptFunc);
    std::string idName(g_impl->IdentifierName(g_ctx, id));
    if (idName != "main") {
        return ast;
    }

    auto scriptFuncBody = g_impl->ScriptFunctionBody(g_ctx, scriptFunc);
    es2panda_AstNode *callee = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("foo"));
    es2panda_AstNode *callExpr = g_impl->CreateCallExpression(g_ctx, callee, nullptr, 0, nullptr, false, false);
    g_impl->AstNodeSetParent(g_ctx, callee, callExpr);
    es2panda_AstNode *newTSNonNullExpr = g_impl->CreateTSNonNullExpression(g_ctx, callExpr);
    g_impl->AstNodeSetParent(g_ctx, callExpr, newTSNonNullExpr);
    es2panda_AstNode *expressionStatement = g_impl->CreateExpressionStatement(g_ctx, newTSNonNullExpr);
    g_impl->AstNodeSetParent(g_ctx, callExpr, expressionStatement);

    es2panda_AstNode *newMainStatements[1] = {expressionStatement};
    g_impl->BlockStatementSetStatements(g_ctx, scriptFuncBody, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, g_ctx);

    return ast;
}

es2panda_AstNode *TransformUpdateTSNonNullExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        return ast;
    }

    es2panda_AstNode *scriptFunc = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    es2panda_AstNode *id = g_impl->ScriptFunctionId(g_ctx, scriptFunc);
    std::string idName(g_impl->IdentifierName(g_ctx, id));
    if (idName != "main") {
        return ast;
    }

    auto scriptFuncBody = g_impl->ScriptFunctionBody(g_ctx, scriptFunc);
    size_t sizeOfStatements = 0;
    auto *statements = g_impl->BlockStatementStatements(g_ctx, scriptFuncBody, &sizeOfStatements);

    es2panda_AstNode *originTSNonNullExpr = g_impl->ExpressionStatementGetExpression(g_ctx, statements[0]);
    es2panda_AstNode *callee = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("test"));
    es2panda_AstNode *callExpr = g_impl->CreateCallExpression(g_ctx, callee, nullptr, 0, nullptr, false, false);
    g_impl->AstNodeSetParent(g_ctx, callee, callExpr);
    es2panda_AstNode *updateTSNonNullExpr = g_impl->UpdateTSNonNullExpression(g_ctx, originTSNonNullExpr, callExpr);
    g_impl->AstNodeSetParent(g_ctx, callExpr, updateTSNonNullExpr);
    es2panda_AstNode *expressionStatement = g_impl->CreateExpressionStatement(g_ctx, updateTSNonNullExpr);
    g_impl->AstNodeSetParent(g_ctx, updateTSNonNullExpr, expressionStatement);

    es2panda_AstNode *newMainStatements[1] = {expressionStatement};
    g_impl->BlockStatementSetStatements(g_ctx, scriptFuncBody, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, g_ctx);

    return ast;
}

/*
 *   Test createing TSNonNullExpression
 *   "test()!;" is changed to "foo()!;"
 */
static bool TestCreateTSNonNullExpression(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateTSNonNullExpression,
                                                const_cast<char *>("transformcreatetsnonnullexpression"));

    std::string expectedStr("foo()!;");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to create tsasexpression." << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test createing TSNonNullExpression
 *   "foo()!;" is changed to "test()!;"
 */
static bool TestUpdateTSNonNullExpression(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateTSNonNullExpression,
                                                const_cast<char *>("transformupdatetsnonnullexpression"));

    std::string expectedStr("test()!;");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update new TSNonNullExpression." << std::endl;
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSNonNullExpression);
    if (!g_tsNonNullExpr) {
        return false;
    }

    if (!Check(context, ast)) {
        return false;
    }

    if (!TestCreateTSNonNullExpression(context, ast)) {
        return false;
    }

    if (!TestUpdateTSNonNullExpression(context, ast)) {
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
