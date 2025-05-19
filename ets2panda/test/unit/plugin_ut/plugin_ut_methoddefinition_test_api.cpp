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
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN
/*
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIsConstConst
 *   AstNodeIsExportedConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   CreateBlockStatement
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSParameterExpression
 *   CreateETSPrimitiveType
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart1
 *   CreateFunctionExpression
 *   CreateFunctionSignature
 *   CreateIdentifier1
 *   CreateIdentifier2
 *   CreateMethodDefinition
 *   CreateScriptFunction
 *   DestroyConfig
 *   IsFunctionDeclaration
 *   IsMethodDefinition
 *   IsVariableDeclaration
 *   MethodDefinitionAddOverload
 *   MethodDefinitionBaseOverloadMethod
 *   MethodDefinitionClearOverloads
 *   MethodDefinitionKindConst
 *   MethodDefinitionOverloadsConst
 *   MethodDefinitionSetBaseOverloadMethod
 *   MethodDefinitionSetOverloads
 *   ScriptFunctionSetIdent
 *   VariableDeclarationKindConst
 */

static std::string source = R"(
    const num = 9;
    export function EXfoo() : int {
        return 2;
    }
    class Display {
        show(value: number): void {};
    }
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_showMethodDefinition = nullptr;
static es2panda_AstNode *g_constStatement = nullptr;
static es2panda_AstNode *g_exportedFunc = nullptr;

static void FindConstStatement(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindConstStatement);
        return;
    }
    Es2pandaVariableDeclarationKind kind = g_impl->VariableDeclarationKindConst(g_ctx, ast);
    if (kind != Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_CONST) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindConstStatement);
        return;
    }
    g_constStatement = ast;
}

static void FindExportedFunction(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindExportedFunction);
        return;
    }

    g_exportedFunc = ast;
}

static void FindShowMethodDefinition(es2panda_AstNode *ast)
{
    if (!g_impl->IsMethodDefinition(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindShowMethodDefinition);
        return;
    }
    Es2pandaMethodDefinitionKind kind = g_impl->MethodDefinitionKindConst(g_ctx, ast);
    if (kind == Es2pandaMethodDefinitionKind::METHOD_DEFINITION_KIND_CONSTRUCTOR) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindShowMethodDefinition);
        return;
    }

    g_showMethodDefinition = ast;
}

static bool Check(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindShowMethodDefinition);
    if (!g_showMethodDefinition) {
        return false;
    }

    size_t size = 0;
    es2panda_AstNode **overloads = g_impl->MethodDefinitionOverloadsConst(context, g_showMethodDefinition, &size);
    if (!overloads) {
        std::cerr << " The overloads is nullptr." << std::endl;
        return false;
    }

    if (size != 0) {
        std::cerr << " The overloads size should be zero." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindConstStatement);
    if (g_constStatement == nullptr) {
        std::cerr << "Fail to find const statement." << std::endl;
        return false;
    }

    bool bRet = g_impl->AstNodeIsConstConst(context, g_constStatement);
    if (!bRet) {
        std::cerr << "Fail to check const statement." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindExportedFunction);
    if (g_exportedFunc == nullptr) {
        std::cerr << "Fail to find exported function." << std::endl;
        return false;
    }

    bRet = g_impl->AstNodeIsExportedConst(context, g_exportedFunc);
    if (!bRet) {
        std::cerr << "Fail to check exported function." << std::endl;
        return false;
    }

    return true;
}

/*
 *  create a overloading method such as show(value: string): void {}
 */
es2panda_AstNode *CreateOverloadingShowMethodDifinition(es2panda_Context *context)
{
    es2panda_AstNode *key = g_impl->CreateIdentifier1(context, const_cast<char *>("show"));
    es2panda_AstNode *body = g_impl->CreateBlockStatement(context, nullptr, 0);

    es2panda_AstNode *partName = g_impl->CreateIdentifier1(context, const_cast<char *>("string"));
    es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart1(context, partName);
    g_impl->AstNodeSetParent(context, partName, part);
    es2panda_AstNode *ref = g_impl->CreateETSTypeReference(context, part);
    g_impl->AstNodeSetParent(context, part, ref);
    es2panda_AstNode *etsParameterEXprName = g_impl->CreateIdentifier2(context, const_cast<char *>("value"), ref);
    g_impl->AstNodeSetParent(context, ref, etsParameterEXprName);
    es2panda_AstNode *param = g_impl->CreateETSParameterExpression(context, etsParameterEXprName, false);
    g_impl->AstNodeSetParent(context, etsParameterEXprName, param);

    es2panda_AstNode *scriptFunction = g_impl->CreateScriptFunction(
        context, body,
        g_impl->CreateFunctionSignature(context, nullptr, &param, 1,
                                        g_impl->CreateETSPrimitiveType(context, PRIMITIVE_TYPE_VOID), false),
        SCRIPT_FUNCTION_FLAGS_NONE, MODIFIER_FLAGS_NONE);
    g_impl->AstNodeSetParent(context, body, scriptFunction);
    es2panda_AstNode *ident = g_impl->CreateIdentifier1(context, const_cast<char *>("show"));
    g_impl->ScriptFunctionSetIdent(context, scriptFunction, ident);
    g_impl->AstNodeSetParent(context, ident, scriptFunction);
    es2panda_AstNode *value = g_impl->CreateFunctionExpression(context, scriptFunction);
    g_impl->AstNodeSetParent(context, scriptFunction, value);

    es2panda_AstNode *overloadMethod = g_impl->CreateMethodDefinition(context, METHOD_DEFINITION_KIND_METHOD, key,
                                                                      value, MODIFIER_FLAGS_PUBLIC, false);
    g_impl->AstNodeSetParent(context, value, overloadMethod);
    g_impl->AstNodeSetParent(context, key, overloadMethod);
    return overloadMethod;
}

/*
 *  Test set overload method and set base overload method.
 */
static bool TestSetOverloadMethod(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *overloadMethod = CreateOverloadingShowMethodDifinition(context);
    if (!overloadMethod) {
        std::cerr << "Fail to create overload method." << std::endl;
        return false;
    }

    g_impl->MethodDefinitionSetOverloads(context, g_showMethodDefinition, &overloadMethod, 1);
    g_impl->AstNodeSetParent(context, overloadMethod, g_showMethodDefinition);

    size_t size = 0;
    es2panda_AstNode **overloads = g_impl->MethodDefinitionOverloadsConst(context, g_showMethodDefinition, &size);
    if (!overloads) {
        std::cerr << " The overloads is nullptr after setting overload." << std::endl;
        return false;
    }
    if (size != 1) {
        std::cerr << "Fail to get overload method." << std::endl;
        return false;
    }

    std::string expectedStr("show(value: string): void {}");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to add overload method." << std::endl;
        return false;
    }

    g_impl->MethodDefinitionSetBaseOverloadMethod(context, g_showMethodDefinition, overloadMethod);
    es2panda_AstNode *baseOverloadMethod = g_impl->MethodDefinitionBaseOverloadMethod(context, g_showMethodDefinition);
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, baseOverloadMethod));
    if (res1.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to set base overload method." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test add overload.
 */
static bool TestAddOverloadMethod(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *overloadMethod = CreateOverloadingShowMethodDifinition(context);
    if (!overloadMethod) {
        std::cerr << "Fail to create overload method." << std::endl;
        return false;
    }
    size_t size = 0;
    g_impl->MethodDefinitionAddOverload(context, g_showMethodDefinition, overloadMethod);
    g_impl->AstNodeSetParent(context, overloadMethod, g_showMethodDefinition);
    es2panda_AstNode **overloads = g_impl->MethodDefinitionOverloadsConst(context, g_showMethodDefinition, &size);
    if (!overloads) {
        std::cerr << " The overloads is nullptr." << std::endl;
        return false;
    }
    if (size != 1) {
        std::cerr << "Fail to add overload method." << std::endl;
        return false;
    }

    std::string expectedStr("show(value: string): void {}");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to add overload method." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test clear overload method after adding overload.
 */
static bool TestClearOverload(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindShowMethodDefinition);
    if (!g_showMethodDefinition) {
        return false;
    }
    size_t size = 0;
    es2panda_AstNode **overloads = g_impl->MethodDefinitionOverloadsConst(context, g_showMethodDefinition, &size);
    if (!overloads) {
        std::cerr << " The overloads is nullptr." << std::endl;
        return false;
    }
    if (size != 1) {
        std::cerr << "The number of overload should be 1." << std::endl;
        return false;
    }

    g_impl->MethodDefinitionClearOverloads(context, g_showMethodDefinition);
    overloads = g_impl->MethodDefinitionOverloadsConst(context, g_showMethodDefinition, &size);
    if (!overloads) {
        std::cerr << " The overloads is nullptr after clearing overload." << std::endl;
        return false;
    }

    if (size != 0) {
        std::cerr << "Fail to clear overload method." << std::endl;
        return false;
    }
    std::string expectedStr("show(value: string): void {}");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) != std::string::npos) {
        std::cerr << "Fail to clear overload method." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Various testing entrances
 */
static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindShowMethodDefinition);
    if (!g_showMethodDefinition) {
        std::cerr << "Fail to find show method definition." << std::endl;
        return false;
    }

    if (!Check(context, ast)) {
        return false;
    }

    if (!TestSetOverloadMethod(context, ast)) {
        return false;
    }

    if (!TestClearOverload(context, ast)) {
        return false;
    }

    if (!TestAddOverloadMethod(context, ast)) {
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
        std::cerr << "Fail to execute on AfterCheck phase" << std::endl;
        g_impl->DestroyConfig(config);
        return retCode;
    }
    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
