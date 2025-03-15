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
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/* *
 * Covered C API List:
 *   es2panda_AstNode *(*CreateETSTuple)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateETSTuple)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateETSTuple1)(es2panda_Context *context, uint32_t size);
 *   es2panda_AstNode *(*UpdateETSTuple1)(es2panda_Context *context, es2panda_AstNode *original, uint32_t size);
 *   es2panda_AstNode *(*CreateETSTuple2)(es2panda_Context *context, es2panda_AstNode **typeList, size_t typeListLen);
 *   es2panda_AstNode *(*UpdateETSTuple2)(es2panda_Context *context, es2panda_AstNode *original,
 *   es2panda_AstNode **typeList, size_t typeListLen);
 *   uint32_t (*ETSTupleGetTupleSizeConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_Type *(*CreateNumberLiteralType)(es2panda_Context *context, double value);
 *   bool (*IsETSTuple)(es2panda_AstNode *ast);
 *   es2panda_AstNode *(*CreateImportExpression)(es2panda_Context *context, es2panda_AstNode *source);
 *   es2panda_AstNode *(*UpdateImportExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                               es2panda_AstNode *source);
 *   es2panda_AstNode *(*ImportExpressionSource)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ImportExpressionSourceConst)(es2panda_Context *context,
 *                                                          es2panda_AstNode *classInstance);
 *   bool (*IsImportExpression)(es2panda_AstNode *ast);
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

static void changeParent(es2panda_AstNode *child)
{
    impl->AstNodeSetParent(newCtx, child, parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    newCtx = context;
    parNode = node;
    impl->AstNodeIterateConst(context, node, changeParent);
}

/*
 *   Create and update ETS tuple nodes.
 */
static bool etsTuple(es2panda_Context *context)
{
    es2panda_AstNode *tuple_node = impl->CreateETSTuple(context);
    PointerIsNullReturnFalse(tuple_node);

    es2panda_AstNode *update_tuple_node = impl->UpdateETSTuple(context, tuple_node);
    PointerIsNullReturnFalse(update_tuple_node);

    if (impl->IsETSTuple(update_tuple_node) == false) {
        return false;
    }

    return true;
}

/*
 *   ETS tuple node size 3
 *   is changed to
 *   5
 */
static bool etsTuple1(es2panda_Context *context)
{
    uint32_t initial_size = 3;
    es2panda_AstNode *tuple_node1 = impl->CreateETSTuple1(context, initial_size);
    PointerIsNullReturnFalse(tuple_node1);

    uint32_t size = impl->ETSTupleGetTupleSizeConst(context, tuple_node1);
    if (size == 0) {
        std::cerr << "Failed to get tuple_node1 size." << std::endl;
        return false;
    }
    uint32_t new_size = 5;
    es2panda_AstNode *updated_tuple = impl->UpdateETSTuple1(context, tuple_node1, new_size);
    PointerIsNullReturnFalse(updated_tuple);
    return true;
}

/*
 *   ETS tuple node typelist {0,1}
 *   is changed to
 *   {0,1,2}
 */
static bool etsTuple2(es2panda_Context *context)
{
    auto *number = impl->CreateNumberLiteral(context, 0);
    es2panda_AstNode *dimensionInit = reinterpret_cast<es2panda_AstNode *>(number);

    auto *number1 = impl->CreateNumberLiteral(context, 1);
    es2panda_AstNode *dimensionInit1 = reinterpret_cast<es2panda_AstNode *>(number1);

    auto *number2 = impl->CreateNumberLiteral(context, 2);
    es2panda_AstNode *dimensionInit2 = reinterpret_cast<es2panda_AstNode *>(number2);

    es2panda_AstNode *typeList[] = {dimensionInit, dimensionInit1};
    size_t typeListLen = sizeof(typeList) / sizeof(typeList[0]);

    es2panda_AstNode *tuple_node2 = impl->CreateETSTuple2(context, typeList, typeListLen);
    PointerIsNullReturnFalse(tuple_node2);

    es2panda_AstNode *typeList1[] = {dimensionInit, dimensionInit1, dimensionInit2};
    typeListLen = sizeof(typeList1) / sizeof(typeList1[0]);

    es2panda_AstNode *update_tuple_node2 = impl->UpdateETSTuple2(context, tuple_node2, typeList1, typeListLen);
    PointerIsNullReturnFalse(update_tuple_node2);

    return true;
}

/*
 *   ImportExpression node source 5
 *   is changed to
 *   add
 */
static bool ImportExpression(es2panda_Context *context)
{
    es2panda_AstNode *importExpr = impl->CreateImportExpression(context, letStatement);
    PointerIsNullReturnFalse(importExpr);

    if (!impl->IsImportExpression(importExpr)) {
        return false;
    }

    es2panda_AstNode *retrievedSource = impl->ImportExpressionSource(context, importExpr);
    PointerIsNullReturnFalse(retrievedSource);

    const es2panda_AstNode *retrievedSource1 = impl->ImportExpressionSourceConst(context, importExpr);
    PointerIsNullReturnFalse(retrievedSource1);

    es2panda_AstNode *callee = impl->CreateStringLiteral1(context, const_cast<char *>("add"));
    es2panda_AstNode *updateimportExpr = impl->UpdateImportExpression(context, importExpr, callee);
    PointerIsNullReturnFalse(updateimportExpr);
    return true;
}

static bool etsTupleHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }

    if (!etsTuple(context)) {
        return false;
    }

    if (!etsTuple1(context)) {
        return false;
    }

    if (!etsTuple2(context)) {
        return false;
    }

    if (!ImportExpression(context)) {
        return false;
    }

    impl->AstNodeForEach(Ast, SetRightParent, context);
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;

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

    if (!etsTupleHandle(context)) {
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
