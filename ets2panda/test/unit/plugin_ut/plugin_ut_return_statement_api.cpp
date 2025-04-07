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
/**
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeParent
 *   AstNodeSetParent
 *   BlockStatementSetStatements
 *   CreateBlockStatement
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSPrimitiveType
 *   CreateFunctionDeclaration
 *   CreateFunctionSignature
 *   CreateIdentifier1
 *   CreateNumberLiteral1
 *   CreateReturnStatement1
 *   CreateScriptFunction
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsFunctionDeclaration
 *   IsReturnStatement
 *   ReturnStatementArgument
 *   ReturnStatementArgumentConst
 *   ReturnStatementSetArgument
 *   ScriptFunctionId
 *   ScriptFunctionSetIdent
 *   UpdateReturnStatement1
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *returnStatement = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main(): int {return 5;}
)");

static void FindReturnStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsReturnStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindReturnStatementLet);
        return;
    }
    returnStatement = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMainDef);
        return;
    }
    auto scriptFun = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    if (scriptFun == nullptr ||
        std::string("main") != g_impl->IdentifierName(g_ctx, g_impl->ScriptFunctionId(g_ctx, scriptFun))) {
        return;
    }
    mainScriptFunc = scriptFun;
}

static void changeParent(es2panda_AstNode *child)
{
    g_impl->AstNodeSetParent(newCtx, child, parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    newCtx = context;
    parNode = node;
    g_impl->AstNodeIterateConst(context, node, changeParent);
}

/*
 *  Test the CreateReturnStatement scene contents
 */
static bool CreateReturnStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindReturnStatementLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || returnStatement == nullptr) {
        return false;
    }

    es2panda_AstNode *number = g_impl->CreateNumberLiteral1(g_ctx, 1);
    es2panda_AstNode *returnStateState = g_impl->CreateReturnStatement1(g_ctx, number);
    es2panda_AstNode *blockState = g_impl->CreateBlockStatement(g_ctx, &returnStateState, 1);

    es2panda_AstNode *retrunType = g_impl->CreateETSPrimitiveType(g_ctx, Es2pandaPrimitiveType::PRIMITIVE_TYPE_INT);
    es2panda_FunctionSignature *funSignature =
        g_impl->CreateFunctionSignature(g_ctx, nullptr, nullptr, 0, retrunType, false);

    es2panda_AstNode *scriptFun = g_impl->CreateScriptFunction(g_ctx, blockState, funSignature, 1, 1);

    es2panda_AstNode *newId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newMain"));
    g_impl->ScriptFunctionSetIdent(g_ctx, scriptFun, newId);

    es2panda_AstNode *functionDecl = g_impl->CreateFunctionDeclaration(g_ctx, scriptFun, nullptr, 0, true);

    es2panda_AstNode *bod = g_impl->AstNodeParent(context, g_impl->AstNodeParent(context, mainScriptFunc));
    es2panda_AstNode *newMainStatements[1] = {functionDecl};
    g_impl->BlockStatementSetStatements(context, bod, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("return 1;") == std::string::npos) {
        std::cout << "Fail to find create function declaration value." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test the UpdateReturnStatement scene contents
 */
static bool UpdateReturnStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindReturnStatementLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || returnStatement == nullptr) {
        return false;
    }

    es2panda_AstNode *number = g_impl->CreateNumberLiteral1(g_ctx, 2);
    es2panda_AstNode *returnStateState = g_impl->UpdateReturnStatement1(g_ctx, returnStatement, number);
    es2panda_AstNode *blockState = g_impl->CreateBlockStatement(g_ctx, &returnStateState, 1);

    es2panda_AstNode *retrunType = g_impl->CreateETSPrimitiveType(g_ctx, Es2pandaPrimitiveType::PRIMITIVE_TYPE_INT);
    es2panda_FunctionSignature *funSignature =
        g_impl->CreateFunctionSignature(g_ctx, nullptr, nullptr, 0, retrunType, false);

    es2panda_AstNode *scriptFun = g_impl->CreateScriptFunction(g_ctx, blockState, funSignature, 1, 1);

    es2panda_AstNode *newId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdateMain"));
    g_impl->ScriptFunctionSetIdent(g_ctx, scriptFun, newId);

    es2panda_AstNode *functionDecl = g_impl->CreateFunctionDeclaration(g_ctx, scriptFun, nullptr, 0, true);

    es2panda_AstNode *bod = g_impl->AstNodeParent(context, g_impl->AstNodeParent(context, mainScriptFunc));
    es2panda_AstNode *newMainStatements[1] = {functionDecl};
    g_impl->BlockStatementSetStatements(context, bod, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("return 2;") == std::string::npos) {
        std::cout << "Fail to find create function declaration value." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test the content of the StatsReturnStatement scene property
 */
static bool StatsReturnStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *number = g_impl->CreateNumberLiteral1(g_ctx, 10);
    g_impl->ReturnStatementSetArgument(g_ctx, returnStatement, number);
    es2panda_AstNode *argument = g_impl->ReturnStatementArgument(context, returnStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, argument), "10") != 0) {
        return false;
    }

    const es2panda_AstNode *argumentConst = g_impl->ReturnStatementArgumentConst(context, returnStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(argumentConst)), "10") != 0) {
        return false;
    }

    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (!CreateReturnStatementHandle(context, ast)) {
        return false;
    }

    if (!UpdateReturnStatementHandle(context, ast)) {
        return false;
    }

    if (!StatsReturnStatementHandle(context, ast)) {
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