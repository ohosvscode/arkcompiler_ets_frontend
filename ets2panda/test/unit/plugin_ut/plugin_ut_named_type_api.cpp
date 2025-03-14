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

/**
 * Covered C API List:
 *   es2panda_AstNode *(*CreateNamedType)(es2panda_Context *context, es2panda_AstNode *name);
 *   es2panda_AstNode *(*UpdateNamedType)(es2panda_Context *context, es2panda_AstNode *original,
 *                                        es2panda_AstNode *name);
 *   const es2panda_AstNode *(*NamedTypeNameConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*NamedTypeTypeParamsConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*NamedTypeIsNullableConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*NamedTypeSetNullable)(es2panda_Context *context, es2panda_AstNode *classInstance, bool nullable);
 *   void (*NamedTypeSetNext)(es2panda_Context *context, es2panda_AstNode *classInstance, es2panda_AstNode *next);
 *   void (*NamedTypeSetTypeParams)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                  es2panda_AstNode *typeParams);
 *   es2panda_AstNode *(*CreateTemplateElement)(es2panda_Context *context);
 *   es2panda_Type *(*CreateUnknownType)(es2panda_Context *context);
 *   bool (*IsNamedType)(es2panda_AstNode *ast);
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
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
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

static bool nameTypedHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }
    es2panda_Type *unknownTypeNode = impl->CreateUnknownType(context);
    if (!unknownTypeNode) {
        std::cerr << "Failed to create unknownTypeNode." << std::endl;
        return false;
    }
    es2panda_AstNode *namedTypeNode = impl->CreateNamedType(context, letStatement);
    if (!namedTypeNode) {
        std::cerr << "Failed to create es2panda_AstNode type node." << std::endl;
        return false;
    }
    if (!impl->IsNamedType(namedTypeNode)) {
        std::cerr << "es2panda_AstNode type error." << std::endl;
        return false;
    }
    impl->NamedTypeSetNullable(context, namedTypeNode, true);
    const es2panda_AstNode *nameConst = impl->NamedTypeNameConst(context, namedTypeNode);
    if (!nameConst) {
        std::cerr << "Failed to get es2panda_AstNode type node name." << std::endl;
        return false;
    }

    es2panda_AstNode *templateTypeNode = impl->CreateTemplateElement(context);
    impl->NamedTypeSetTypeParams(context, namedTypeNode, templateTypeNode);
    const es2panda_AstNode *typeParamsConst = impl->NamedTypeTypeParamsConst(context, namedTypeNode);
    if (!typeParamsConst) {
        std::cerr << "Failed to get es2panda_AstNode type param." << std::endl;
        return false;
    }
    bool isNullable = impl->NamedTypeIsNullableConst(context, namedTypeNode);
    std::cout << "Is Nullable:" << isNullable << std::endl;
    es2panda_AstNode *updatedNamedTypeNode = impl->UpdateNamedType(context, namedTypeNode, mainScriptFunc);
    if (!updatedNamedTypeNode) {
        std::cerr << "Failed to update es2panda_AstNode type node." << std::endl;
        return false;
    }

    impl->NamedTypeSetNext(context, updatedNamedTypeNode, templateTypeNode);
    impl->AstNodeForEach(Ast, SetRightParent, context);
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

    if (!nameTypedHandle(context)) {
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
