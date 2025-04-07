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
 *   AstNodeDumpJSONConst
 *   AstNodeDumpEtsSrcConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeParent
 *   AstNodeSetParent
 *   BlockStatementSetStatements
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSPrimitiveType
 *   CreateFunctionDeclaration
 *   CreateFunctionDeclaration1
 *   CreateFunctionSignature
 *   CreateIdentifier1
 *   CreateScriptFunction
 *   DestroyConfig
 *   FunctionDeclarationAnnotationsConst
 *   FunctionDeclarationFunction
 *   FunctionDeclarationFunctionConst
 *   FunctionDeclarationIsAnonymousConst
 *   FunctionDeclarationSetAnnotations
 *   IdentifierName
 *   IsFunctionDeclaration
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   ScriptFunctionSetIdent
 *   UpdateFunctionDeclaration
 *   UpdateFunctionDeclaration1
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *functionDeclaration = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main(): int {return 5;}
)");

static void FindFunctionDeclarationLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindFunctionDeclarationLet);
        return;
    }
    functionDeclaration = ast;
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
 *  Test the CreateFunctionDeclaration scene contents
 */
static bool CreateFunctionDeclarationHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindFunctionDeclarationLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || functionDeclaration == nullptr) {
        return false;
    }

    es2panda_AstNode *retrunType = g_impl->CreateETSPrimitiveType(g_ctx, Es2pandaPrimitiveType::PRIMITIVE_TYPE_INT);
    es2panda_FunctionSignature *funSignature =
        g_impl->CreateFunctionSignature(g_ctx, nullptr, nullptr, 0, retrunType, false);
    es2panda_AstNode *body = g_impl->ScriptFunctionBody(g_ctx, mainScriptFunc);
    es2panda_AstNode *scriptFun = g_impl->CreateScriptFunction(g_ctx, body, funSignature, 1, 1);

    es2panda_AstNode *newId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newMain"));
    g_impl->ScriptFunctionSetIdent(g_ctx, scriptFun, newId);

    es2panda_AstNode *functionDecl = g_impl->CreateFunctionDeclaration(g_ctx, scriptFun, nullptr, 0, true);

    es2panda_AstNode *bod = g_impl->AstNodeParent(context, g_impl->AstNodeParent(context, mainScriptFunc));
    es2panda_AstNode *newMainStatements[1] = {functionDecl};
    g_impl->BlockStatementSetStatements(context, bod, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("function newMain():") == std::string::npos) {
        std::cout << "Fail to find create function declaration value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the CreateFunctionDeclaration1 scene contents
 */
static bool CreateFunctionDeclaration1Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindFunctionDeclarationLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || functionDeclaration == nullptr) {
        return false;
    }

    es2panda_AstNode *retrunType = g_impl->CreateETSPrimitiveType(g_ctx, Es2pandaPrimitiveType::PRIMITIVE_TYPE_INT);
    es2panda_FunctionSignature *funSignature =
        g_impl->CreateFunctionSignature(g_ctx, nullptr, nullptr, 0, retrunType, false);
    es2panda_AstNode *body = g_impl->ScriptFunctionBody(g_ctx, mainScriptFunc);
    es2panda_AstNode *scriptFun = g_impl->CreateScriptFunction(g_ctx, body, funSignature, 1, 1);

    es2panda_AstNode *newId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newMain"));
    g_impl->ScriptFunctionSetIdent(g_ctx, scriptFun, newId);

    es2panda_AstNode *functionDecl = g_impl->CreateFunctionDeclaration1(g_ctx, scriptFun, true);

    es2panda_AstNode *bod = g_impl->AstNodeParent(context, g_impl->AstNodeParent(context, mainScriptFunc));
    es2panda_AstNode *newMainStatements[1] = {functionDecl};
    g_impl->BlockStatementSetStatements(context, bod, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("function newMain():") == std::string::npos) {
        std::cout << "Fail to find create function declaration value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the UpdateFunctionDeclaration scene contents
 */
static bool UpdateFunctionDeclarationHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindFunctionDeclarationLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || functionDeclaration == nullptr) {
        return false;
    }

    es2panda_AstNode *retrunType = g_impl->CreateETSPrimitiveType(g_ctx, Es2pandaPrimitiveType::PRIMITIVE_TYPE_INT);
    es2panda_FunctionSignature *funSignature =
        g_impl->CreateFunctionSignature(g_ctx, nullptr, nullptr, 0, retrunType, false);
    es2panda_AstNode *body = g_impl->ScriptFunctionBody(g_ctx, mainScriptFunc);
    es2panda_AstNode *scriptFun = g_impl->CreateScriptFunction(g_ctx, body, funSignature, 1, 1);

    es2panda_AstNode *newId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateMain"));
    g_impl->ScriptFunctionSetIdent(g_ctx, scriptFun, newId);

    es2panda_AstNode *functionDecl =
        g_impl->UpdateFunctionDeclaration(g_ctx, functionDeclaration, scriptFun, nullptr, 0, true);

    es2panda_AstNode *bod = g_impl->AstNodeParent(context, g_impl->AstNodeParent(context, mainScriptFunc));
    es2panda_AstNode *newMainStatements[1] = {functionDecl};
    g_impl->BlockStatementSetStatements(context, bod, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("function updateMain():") == std::string::npos) {
        std::cout << "Fail to find update function declaration value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the UpdateFunctionDeclaration1 scene contents
 */
static bool UpdateFunctionDeclaration1Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindFunctionDeclarationLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || functionDeclaration == nullptr) {
        return false;
    }

    es2panda_AstNode *retrunType = g_impl->CreateETSPrimitiveType(g_ctx, Es2pandaPrimitiveType::PRIMITIVE_TYPE_INT);
    es2panda_FunctionSignature *funSignature =
        g_impl->CreateFunctionSignature(g_ctx, nullptr, nullptr, 0, retrunType, false);
    es2panda_AstNode *body = g_impl->ScriptFunctionBody(g_ctx, mainScriptFunc);
    es2panda_AstNode *scriptFun = g_impl->CreateScriptFunction(g_ctx, body, funSignature, 1, 1);

    es2panda_AstNode *newId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateMain"));
    g_impl->ScriptFunctionSetIdent(g_ctx, scriptFun, newId);

    es2panda_AstNode *functionDecl = g_impl->UpdateFunctionDeclaration1(g_ctx, functionDeclaration, scriptFun, true);

    es2panda_AstNode *bod = g_impl->AstNodeParent(context, g_impl->AstNodeParent(context, mainScriptFunc));
    es2panda_AstNode *newMainStatements[1] = {functionDecl};
    g_impl->BlockStatementSetStatements(context, bod, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("function updateMain():") == std::string::npos) {
        std::cout << "Fail to find update function declaration value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the content of the StatsFunctionDeclaration scene property
 */
static bool StatsFunctionDeclarationHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *fun = g_impl->FunctionDeclarationFunction(context, functionDeclaration);
    std::string strFun(g_impl->AstNodeDumpEtsSrcConst(context, fun));
    if (strFun.find("(): int") == std::string::npos) {
        std::cout << "function declaration comparison failed." << std::endl;
        return false;
    }

    const es2panda_AstNode *funConst = g_impl->FunctionDeclarationFunctionConst(context, functionDeclaration);
    std::string strFunConst(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(funConst)));
    if (strFunConst.find("(): int") == std::string::npos) {
        std::cout << "function declaration comparison failed." << std::endl;
        return false;
    }

    size_t len = 1;
    es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
    g_impl->FunctionDeclarationSetAnnotations(context, functionDeclaration, &ident, len);
    es2panda_AstNode **consequent = g_impl->FunctionDeclarationAnnotationsConst(context, functionDeclaration, &len);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *consequent), "a") != 0) {
        return false;
    }

    if (!g_impl->FunctionDeclarationIsAnonymousConst(context, functionDeclaration)) {
        return false;
    }

    es2panda_Type *returnType = g_impl->ReturnStatementReturnType(context, functionDeclaration);
    if (!returnType) {
        return false;
    }

    const es2panda_Type *returnTypeConst = g_impl->ReturnStatementReturnTypeConst(context, functionDeclaration);
    if (!returnTypeConst) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (!CreateFunctionDeclarationHandle(context, ast)) {
        return false;
    }

    if (!CreateFunctionDeclaration1Handle(context, ast)) {
        return false;
    }

    if (!UpdateFunctionDeclarationHandle(context, ast)) {
        return false;
    }

    if (!UpdateFunctionDeclaration1Handle(context, ast)) {
        return false;
    }

    if (!StatsFunctionDeclarationHandle(context, ast)) {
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