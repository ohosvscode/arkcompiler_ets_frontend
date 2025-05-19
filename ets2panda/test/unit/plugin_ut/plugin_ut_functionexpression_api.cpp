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
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIsAbstractConst
 *   AstNodeIsConstructorConst
 *   AstNodeIsPrivateConst
 *   AstNodeIsProtectedConst
 *   AstNodeIsPublicConst
 *   AstNodeIterateConst
 *   AstNodeName
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   ContextProgram
 *   CreateConfig
 *   CreateContextFromString
 *   CreateFunctionExpression
 *   CreateFunctionExpression1
 *   CreateIdentifier1
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   FunctionExpressionFunction
 *   FunctionExpressionFunctionConst
 *   FunctionExpressionId
 *   FunctionExpressionIsAnonymousConst
 *   IdentifierName
 *   IdentifierNameConst
 *   IsFunctionDeclaration
 *   IsFunctionExpression
 *   IsMethodDefinition
 *   IsVariableDeclaration
 *   MethodDefinitionFunction
 *   MethodDefinitionFunctionConst
 *   MethodDefinitionIsConstructorConst
 *   MethodDefinitionIsExtensionMethodConst
 *   MethodDefinitionKindConst
 *   ProgramAst
 *   ScriptFunctionId
 *   ScriptFunctionSetIdent
 *   UpdateFunctionExpression
 *   UpdateFunctionExpression1
 *   UpdateMethodDefinition
 */

static std::string g_source(R"(
class Compute {
    add() { return 5; };
}

function main()
{
    let a = 5;
}
)");
static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *g_letStatement = nullptr;
static es2panda_AstNode *g_mainScriptFunc = nullptr;
static es2panda_AstNode *g_constructorDef = nullptr;
static es2panda_AstNode *g_nonConstructorFuncExpr = nullptr;
static es2panda_AstNode *g_mainDef = nullptr;
static es2panda_Context *g_ctx = nullptr;
static std::string g_mainFuncName = "main";

static void FindLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLet);
        return;
    }
    g_letStatement = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsMethodDefinition(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMainDef);
        return;
    }

    g_mainDef = ast;
}

static void FindMainFuncDecl(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMainFuncDecl);
        return;
    }
    auto scriptFunc = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    if (!scriptFunc ||
        std::string(g_mainFuncName) != g_impl->IdentifierName(g_ctx, g_impl->ScriptFunctionId(g_ctx, scriptFunc))) {
        return;
    }
    g_mainScriptFunc = scriptFunc;
}

static void FindConstructorDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsMethodDefinition(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindConstructorDef);
        return;
    }
    if (g_impl->MethodDefinitionKindConst(g_ctx, ast) !=
        Es2pandaMethodDefinitionKind::METHOD_DEFINITION_KIND_CONSTRUCTOR) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindConstructorDef);
        return;
    }
    g_constructorDef = ast;
}

static void FindFunctionExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindFunctionExpression);
        return;
    }

    g_nonConstructorFuncExpr = ast;
}

/*
 *  Test function expression properties related to the main function node and other CAPIs
 */
static bool CheckFuntionDefinitionEx(es2panda_Context *context)
{
    if (g_impl->MethodDefinitionKindConst(context, g_constructorDef) !=
        Es2pandaMethodDefinitionKind::METHOD_DEFINITION_KIND_CONSTRUCTOR) {
        std::cerr << "The g_constructorDef has wrong method definition kind." << std::endl;
        return false;
    }

    es2panda_AstNode *constructorScriptFunc = g_impl->MethodDefinitionFunction(context, g_constructorDef);
    es2panda_AstNode *id = g_impl->ScriptFunctionId(context, constructorScriptFunc);
    if (strcmp(g_impl->IdentifierName(context, id), "constructor") != 0) {
        std::cerr << "The g_constructorDef identifier should be constructor." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test function expression properties related to the main function node and other CAPIs
 */
static bool CheckFuntionDefinition(es2panda_Context *context, es2panda_AstNode *methodDef)
{
    char const *name = g_impl->AstNodeName(methodDef);
    if (name == nullptr) {
        std::cerr << "The methodDef has abnormal name." << std::endl;
        return false;
    }

    const std::string identName =
        std::string(g_impl->IdentifierNameConst(context, g_impl->ScriptFunctionId(g_ctx, g_mainScriptFunc)));
    if (identName != g_mainFuncName) {
        std::cerr << "The methodDef has wrong identifier name: " << identName << std::endl;
        return false;
    }

    if (g_impl->MethodDefinitionIsConstructorConst(context, methodDef)) {
        std::cerr << "The methodDef should't be constructor method." << std::endl;
        return false;
    }

    if (g_impl->MethodDefinitionIsExtensionMethodConst(context, methodDef)) {
        std::cerr << "The methodDef should't be extension method." << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsAbstractConst(context, methodDef)) {
        std::cerr << "The methodDef should't be abstract, please check it." << std::endl;
        return false;
    }

    if (!g_impl->AstNodeIsPublicConst(context, methodDef)) {
        std::cerr << "The methodDef should be public, please check it." << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsProtectedConst(context, methodDef)) {
        std::cerr << "The methodDef is protected, please check it." << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsPrivateConst(context, methodDef)) {
        std::cerr << "The methodDef is private, please check it." << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsConstructorConst(context, methodDef)) {
        std::cerr << "The methodDef shouldn't be constructor, please check it." << std::endl;
        return false;
    }

    if (!CheckFuntionDefinitionEx(context)) {
        return false;
    }

    return true;
}

/*
 *  Test function expression properties related to the main function node
 */
static bool Check(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!CheckFuntionDefinition(context, g_mainScriptFunc)) {
        return false;
    }

    const es2panda_AstNode *scriptFunc = g_impl->MethodDefinitionFunctionConst(context, g_mainDef);
    es2panda_AstNode *id = g_impl->ScriptFunctionId(context, const_cast<es2panda_AstNode *>(scriptFunc));
    if (strcmp(g_impl->IdentifierName(context, id), "constructor") != 0) {
        std::cerr << "The g_mainDef identifier should be constructor." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindFunctionExpression);
    if (!g_nonConstructorFuncExpr) {
        std::cerr << "Fail to find g_nonConstructorFuncExpr." << std::endl;
        return false;
    }

    if (!g_impl->IsFunctionExpression(g_nonConstructorFuncExpr)) {
        std::cerr << "The g_nonConstructorFuncExpr should be function expression." << std::endl;
        return false;
    }

    const es2panda_AstNode *funcExprConst = g_impl->FunctionExpressionFunctionConst(context, g_nonConstructorFuncExpr);
    if (funcExprConst == nullptr) {
        std::cerr << "The funcExprConst shouldn't be nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *funcExpr = g_impl->FunctionExpressionFunction(context, g_nonConstructorFuncExpr);
    if (funcExpr == nullptr) {
        std::cerr << "The funcExpr shouldn't be nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *ident = g_impl->ScriptFunctionId(context, funcExpr);
    if (ident == nullptr) {
        std::cerr << "The ident shouldn't be nullptr." << std::endl;
        return false;
    }

    if (strcmp(g_impl->IdentifierName(context, ident), "constructor") != 0) {
        std::cerr << "The ident should be constructor." << std::endl;
        return false;
    }

    es2panda_AstNode *idNode = g_impl->FunctionExpressionId(context, g_nonConstructorFuncExpr);
    if (idNode != nullptr) {
        std::cerr << "The idNode should be nullptr." << std::endl;
        return false;
    }

    if (!g_impl->FunctionExpressionIsAnonymousConst(context, g_nonConstructorFuncExpr)) {
        std::cerr << "The g_nonConstructorFuncExpr should be anonymous function expression." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateFunctionExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsMethodDefinition(ast)) {
        es2panda_AstNode *scriptFunc = g_impl->MethodDefinitionFunction(g_ctx, ast);
        es2panda_AstNode *id = g_impl->ScriptFunctionId(g_ctx, scriptFunc);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName == "constructor") {
            return ast;
        }

        g_impl->AstNodeIterateConst(g_ctx, ast, FindFunctionExpression);
        if (!g_nonConstructorFuncExpr) {
            return ast;
        }

        es2panda_AstNode *newIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("sum"));
        g_impl->ScriptFunctionSetIdent(g_ctx, scriptFunc, newIdent);
        g_impl->AstNodeSetParent(g_ctx, newIdent, scriptFunc);
        es2panda_AstNode *newFuncExpr = g_impl->CreateFunctionExpression(g_ctx, scriptFunc);
        g_impl->AstNodeSetParent(g_ctx, scriptFunc, newFuncExpr);
        es2panda_AstNode *updateMethodDef =
            g_impl->UpdateMethodDefinition(g_ctx, ast, Es2pandaMethodDefinitionKind::METHOD_DEFINITION_KIND_METHOD,
                                           newIdent, newFuncExpr, MODIFIER_FLAGS_PUBLIC, false);
        g_impl->AstNodeSetParent(g_ctx, newIdent, updateMethodDef);
        g_impl->AstNodeSetParent(g_ctx, newFuncExpr, updateMethodDef);

        return updateMethodDef;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateFunctionExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsMethodDefinition(ast)) {
        es2panda_AstNode *scriptFunc = g_impl->MethodDefinitionFunction(g_ctx, ast);
        es2panda_AstNode *id = g_impl->ScriptFunctionId(g_ctx, scriptFunc);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName == "constructor") {
            return ast;
        }

        g_impl->AstNodeIterateConst(g_ctx, ast, FindFunctionExpression);
        if (!g_nonConstructorFuncExpr) {
            return ast;
        }

        es2panda_AstNode *newIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("plus"));
        g_impl->ScriptFunctionSetIdent(g_ctx, scriptFunc, newIdent);
        g_impl->AstNodeSetParent(g_ctx, newIdent, scriptFunc);
        es2panda_AstNode *newFuncExpr = g_impl->UpdateFunctionExpression(g_ctx, g_nonConstructorFuncExpr, scriptFunc);
        g_impl->AstNodeSetParent(g_ctx, scriptFunc, newFuncExpr);
        es2panda_AstNode *updateMethodDef =
            g_impl->UpdateMethodDefinition(g_ctx, ast, Es2pandaMethodDefinitionKind::METHOD_DEFINITION_KIND_METHOD,
                                           newIdent, newFuncExpr, MODIFIER_FLAGS_PUBLIC, false);
        g_impl->AstNodeSetParent(g_ctx, newIdent, updateMethodDef);
        g_impl->AstNodeSetParent(g_ctx, newFuncExpr, updateMethodDef);

        return updateMethodDef;
    }

    return ast;
}

/*
 *   Test function expression create interface
 *   The function expression identifier is changed from "add()" to "sum()"
 */
static bool TestFunctionExpressionCreate(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateFunctionExpression,
                                                const_cast<char *>("transformcreatefunctionexpression"));

    std::string expectedStr("sum()");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to create new sum function expression." << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test function expression update interface
 *   The function expression identifier is changed from "sum()" to "plus();"
 */
static bool TestFunctionExpressionUpdate(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateFunctionExpression,
                                                const_cast<char *>("transformupdatefunctionexpression"));

    std::string expectedStr("plus()");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update sum function expression with new name." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateFunctionExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsMethodDefinition(ast)) {
        es2panda_AstNode *scriptFunc = g_impl->MethodDefinitionFunction(g_ctx, ast);
        es2panda_AstNode *id = g_impl->ScriptFunctionId(g_ctx, scriptFunc);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName == "constructor") {
            return ast;
        }

        g_impl->AstNodeIterateConst(g_ctx, ast, FindFunctionExpression);
        if (!g_nonConstructorFuncExpr) {
            return ast;
        }

        es2panda_AstNode *newIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("minus"));
        es2panda_AstNode *newFuncExpr = g_impl->CreateFunctionExpression1(g_ctx, newIdent, scriptFunc);
        g_impl->AstNodeSetParent(g_ctx, newIdent, newFuncExpr);
        g_impl->AstNodeSetParent(g_ctx, scriptFunc, newFuncExpr);
        es2panda_AstNode *updateMethodDef =
            g_impl->UpdateMethodDefinition(g_ctx, ast, Es2pandaMethodDefinitionKind::METHOD_DEFINITION_KIND_METHOD,
                                           newIdent, newFuncExpr, MODIFIER_FLAGS_PUBLIC, false);
        g_impl->AstNodeSetParent(g_ctx, newIdent, updateMethodDef);
        g_impl->AstNodeSetParent(g_ctx, newFuncExpr, updateMethodDef);

        return updateMethodDef;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateFunctionExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsMethodDefinition(ast)) {
        es2panda_AstNode *scriptFunc = g_impl->MethodDefinitionFunction(g_ctx, ast);
        es2panda_AstNode *id = g_impl->ScriptFunctionId(g_ctx, scriptFunc);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName == "constructor") {
            return ast;
        }

        g_impl->AstNodeIterateConst(g_ctx, ast, FindFunctionExpression);
        if (!g_nonConstructorFuncExpr) {
            return ast;
        }

        es2panda_AstNode *newIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("multiply"));
        es2panda_AstNode *newFuncExpr =
            g_impl->UpdateFunctionExpression1(g_ctx, g_nonConstructorFuncExpr, newIdent, scriptFunc);
        g_impl->AstNodeSetParent(g_ctx, newIdent, newFuncExpr);
        g_impl->AstNodeSetParent(g_ctx, scriptFunc, newFuncExpr);
        es2panda_AstNode *updateMethodDef =
            g_impl->UpdateMethodDefinition(g_ctx, ast, Es2pandaMethodDefinitionKind::METHOD_DEFINITION_KIND_METHOD,
                                           newIdent, newFuncExpr, MODIFIER_FLAGS_PUBLIC, false);
        g_impl->AstNodeSetParent(g_ctx, newIdent, updateMethodDef);
        g_impl->AstNodeSetParent(g_ctx, newFuncExpr, updateMethodDef);

        return updateMethodDef;
    }

    return ast;
}

/*
 *   Test function expression create1 interface
 *   The function expression identifier is changed from "plus()" to "minus();"
 */
static bool TestFunctionExpressionHandleWithNamedIdentifierCreate(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateFunctionExpression1,
                                                const_cast<char *>("transformcreatefunctionexpression1"));

    std::string expectedStr("minus()");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update plus function expression with new minus name." << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test function expression update1 interface
 *   The function expression identifier is changed from "minus()" to "mutiply();"
 */
static bool TestFunctionExpressionHandleWithNamedIdentifierUpdate(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateFunctionExpression1,
                                                const_cast<char *>("transformupdatefunctionexpression1"));

    std::string expectedStr("multiply()");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update minus function expression with new multiply name." << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test function expression CAPIs
 */
static bool TestFunctionExpression(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindMainDef);
    if (!g_mainDef) {
        std::cerr << "" << std::endl;
        return false;
    }

    if (!Check(context, ast)) {
        return false;
    }

    if (!TestFunctionExpressionCreate(context, ast)) {
        return false;
    }

    if (!TestFunctionExpressionUpdate(context, ast)) {
        return false;
    }

    if (!TestFunctionExpressionHandleWithNamedIdentifierCreate(context, ast)) {
        return false;
    }

    if (!TestFunctionExpressionHandleWithNamedIdentifierUpdate(context, ast)) {
        return false;
    }

    return true;
}

/*
 *  Various testing entrances
 */
static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_ctx = context;
    g_impl->AstNodeIterateConst(context, ast, FindLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainFuncDecl);
    g_impl->AstNodeIterateConst(context, ast, FindConstructorDef);

    if (!g_letStatement || !g_mainScriptFunc || !g_constructorDef) {
        return false;
    }

    if (!TestFunctionExpression(context, ast)) {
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
    g_ctx = g_impl->CreateContextFromString(config, g_source.data(), argv[argc - 1]);
    if (!g_ctx) {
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
