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
 * AllocMemory
 * AstNodeIterateConst
 * AstNodeSetParent
 * CreateBlockStatement
 * CreateConfig
 * CreateContextFromString
 * CreateETSPrimitiveType
 * CreateFunctionExpression
 * CreateFunctionSignature
 * CreateIdentifier1
 * CreateMethodDefinition
 * CreateScriptFunction
 * CreateTSInterfaceBody
 * CreateTSInterfaceDeclaration
 * DestroyConfig
 * IsMethodDefinition
 * MethodDefinitionAsyncPairMethod
 * MethodDefinitionAsyncPairMethodConst
 * MethodDefinitionBaseOverloadMethod
 * MethodDefinitionHasOverload
 * MethodDefinitionOverloadsConst
 * MethodDefinitionResolveReferencesConst
 * ScriptFunctionSetIdent
 * UpdateTSInterfaceDeclaration
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *methodDefinition = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static std::string source = R"(
class Demo {
    run(arg: string): void {}
}
)";

static void FindMethodDefinitionLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsMethodDefinition(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMethodDefinitionLet);
        return;
    }
    methodDefinition = ast;
}

/*
 * Test the content of the CreateMethodDefinition scene property
 */
static es2panda_AstNode *CreateMethodDefinitionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *key = g_impl->CreateIdentifier1(context, const_cast<char *>("inter"));
    es2panda_AstNode *body = g_impl->CreateBlockStatement(context, nullptr, 0);
    auto *scriptFuncId = g_impl->CreateIdentifier1(context, const_cast<char *>("inter"));

    es2panda_AstNode *scriptFunction = g_impl->CreateScriptFunction(
        context, body,
        g_impl->CreateFunctionSignature(context, nullptr, nullptr, 0,
                                        g_impl->CreateETSPrimitiveType(context, PRIMITIVE_TYPE_VOID), false),
        SCRIPT_FUNCTION_FLAGS_NONE, MODIFIER_FLAGS_NONE);

    g_impl->ScriptFunctionSetIdent(context, scriptFunction, scriptFuncId);
    g_impl->AstNodeSetParent(context, body, scriptFunction);
    g_impl->AstNodeSetParent(context, scriptFuncId, scriptFunction);

    es2panda_AstNode *value = g_impl->CreateFunctionExpression(context, scriptFunction);
    g_impl->AstNodeSetParent(context, scriptFunction, value);

    es2panda_AstNode *func =
        g_impl->CreateMethodDefinition(context, METHOD_DEFINITION_KIND_METHOD, key, value, MODIFIER_FLAGS_NONE, false);
    g_impl->AstNodeSetParent(context, key, func);
    g_impl->AstNodeSetParent(context, value, func);

    auto *interfaceId = g_impl->CreateIdentifier1(context, const_cast<char *>("MyInterface"));
    es2panda_AstNode **interfaceMembers =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(context, 1, sizeof(es2panda_AstNode *)));
    interfaceMembers[0] = func;

    es2panda_AstNode *interfaceBody = g_impl->CreateTSInterfaceBody(context, interfaceMembers, 1);
    g_impl->AstNodeSetParent(context, func, interfaceBody);

    es2panda_AstNode *interfaceDecl =
        g_impl->CreateTSInterfaceDeclaration(context, nullptr, 0, interfaceId, nullptr, interfaceBody, false, false);
    g_impl->AstNodeSetParent(context, interfaceBody, interfaceDecl);
    g_impl->AstNodeSetParent(context, interfaceId, interfaceDecl);
    return interfaceDecl;
}

/*
 * Test the content of the CreateTSInterfaceDeclaration scene property
 */
static es2panda_AstNode *UpdateMethodDefinitionHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *key = g_impl->CreateIdentifier1(context, const_cast<char *>("inter"));
    es2panda_AstNode *body = g_impl->CreateBlockStatement(context, nullptr, 0);
    auto *scriptFuncId = g_impl->CreateIdentifier1(context, const_cast<char *>("inter"));

    es2panda_AstNode *scriptFunction = g_impl->CreateScriptFunction(
        context, body,
        g_impl->CreateFunctionSignature(context, nullptr, nullptr, 0,
                                        g_impl->CreateETSPrimitiveType(context, PRIMITIVE_TYPE_VOID), false),
        SCRIPT_FUNCTION_FLAGS_NONE, MODIFIER_FLAGS_NONE);

    g_impl->ScriptFunctionSetIdent(context, scriptFunction, scriptFuncId);
    g_impl->AstNodeSetParent(context, body, scriptFunction);
    g_impl->AstNodeSetParent(context, scriptFuncId, scriptFunction);

    es2panda_AstNode *value = g_impl->CreateFunctionExpression(context, scriptFunction);
    g_impl->AstNodeSetParent(context, scriptFunction, value);

    es2panda_AstNode *func =
        g_impl->CreateMethodDefinition(context, METHOD_DEFINITION_KIND_METHOD, key, value, MODIFIER_FLAGS_NONE, false);
    g_impl->AstNodeSetParent(context, key, func);
    g_impl->AstNodeSetParent(context, value, func);

    auto *interfaceId = g_impl->CreateIdentifier1(context, const_cast<char *>("NewMyInterface"));
    es2panda_AstNode **interfaceMembers =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(context, 1, sizeof(es2panda_AstNode *)));
    interfaceMembers[0] = func;

    es2panda_AstNode *interfaceBody = g_impl->CreateTSInterfaceBody(context, interfaceMembers, 1);
    g_impl->AstNodeSetParent(context, func, interfaceBody);

    es2panda_AstNode *interfaceDecl = g_impl->UpdateTSInterfaceDeclaration(context, ast, nullptr, 0, interfaceId,
                                                                           nullptr, interfaceBody, false, false);
    g_impl->AstNodeSetParent(context, interfaceBody, interfaceDecl);
    g_impl->AstNodeSetParent(context, interfaceId, interfaceDecl);
    return interfaceDecl;
}

/*
 * Test the content of the MethodDefinition api
 */
static bool TestMethodDefinitionApi(es2panda_Context *context, es2panda_AstNode *ast)
{
    size_t annotationsCount = 0;
    es2panda_AstNode **overloadsConst = g_impl->MethodDefinitionOverloadsConst(context, ast, &annotationsCount);
    if (overloadsConst == nullptr) {
        std::cerr << "Fail to get method definition overloads." << std::endl;
        return false;
    }

    const es2panda_AstNode *baseOverloadConst = g_impl->MethodDefinitionBaseOverloadMethod(context, ast);
    if (baseOverloadConst != nullptr) {
        std::cerr << "baseOverloadConst is not nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *baseOverload = g_impl->MethodDefinitionBaseOverloadMethod(context, ast);
    if (baseOverload != nullptr) {
        std::cerr << "baseOverload is not nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *asyncPair = g_impl->MethodDefinitionAsyncPairMethod(context, ast);
    if (asyncPair != nullptr) {
        std::cerr << "asyncPair is not nullptr." << std::endl;
        return false;
    }

    const es2panda_AstNode *asyncPairConst = g_impl->MethodDefinitionAsyncPairMethodConst(context, ast);
    if (asyncPairConst != nullptr) {
        std::cerr << "asyncPairConst is not nullptr." << std::endl;
        return false;
    }

    if (g_impl->MethodDefinitionHasOverload(context, ast, methodDefinition)) {
        std::cerr << "Fail to get has overload method." << std::endl;
        return false;
    }

    g_impl->MethodDefinitionResolveReferencesConst(context, ast, FindMethodDefinitionLet);

    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindMethodDefinitionLet);
    if (methodDefinition == nullptr) {
        std::cerr << "Fail to create method definition." << std::endl;
        return false;
    }

    es2panda_AstNode *method = CreateMethodDefinitionHandle(context, ast);
    AppendStatementToProgram(context, ast, method);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindMethodDefinitionLet);

    if (methodDefinition == nullptr) {
        std::cerr << "Fail to create method definition." << std::endl;
        return false;
    }

    if (!TestMethodDefinitionApi(context, methodDefinition)) {
        std::cerr << "Fail to test method definition api." << std::endl;
        return false;
    }
    es2panda_AstNode *newmethod = UpdateMethodDefinitionHandle(context, ast);
    AppendStatementToProgram(context, ast, newmethod);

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