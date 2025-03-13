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
 * es2panda_AstNode *(*CreateOpaqueTypeNode)(es2panda_Context *context, es2panda_Type *type);
 * es2panda_AstNode *(*UpdateOpaqueTypeNode)(es2panda_Context *context, es2panda_AstNode *original, es2panda_Type
 * *type); es2panda_AstNode *(*CreateOpaqueTypeNode1)(es2panda_Context *context); es2panda_AstNode
 * *(*UpdateOpaqueTypeNode1)(es2panda_Context *context, es2panda_AstNode *original);
 */
static es2panda_Impl *impl = nullptr;
static auto source = std::string("function main() { let a = 1; }");

static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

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

static bool OpaqueTypeNodeTest(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr) {
        return false;
    }

    es2panda_Type *mockType = impl->CreateNullType(context);
    if (mockType == nullptr) {
        std::cerr << "Failed to create mock type." << std::endl;
        return false;
    }

    es2panda_AstNode *opaqueTypeNode = impl->CreateOpaqueTypeNode(context, mockType);
    if (opaqueTypeNode == nullptr) {
        std::cerr << "Failed to create opaque type node." << std::endl;
        return false;
    }
    std::cout << impl->AstNodeDumpJSONConst(context, opaqueTypeNode) << std::endl;

    es2panda_AstNode *updatedOpaqueTypeNode = impl->UpdateOpaqueTypeNode(context, opaqueTypeNode, mockType);
    if (updatedOpaqueTypeNode == nullptr) {
        std::cerr << "Failed to update opaque type node." << std::endl;
        return false;
    }
    std::cout << impl->AstNodeDumpJSONConst(context, updatedOpaqueTypeNode) << std::endl;

    es2panda_AstNode *opaqueTypeNode1 = impl->CreateOpaqueTypeNode1(context);
    if (opaqueTypeNode1 == nullptr) {
        std::cerr << "Failed to create opaque type node 1." << std::endl;
        return false;
    }
    std::cout << impl->AstNodeDumpJSONConst(context, opaqueTypeNode1) << std::endl;

    es2panda_AstNode *updatedOpaqueTypeNode1 = impl->UpdateOpaqueTypeNode1(context, opaqueTypeNode1);
    if (updatedOpaqueTypeNode1 == nullptr) {
        std::cerr << "Failed to update opaque type node 1." << std::endl;
        return false;
    }
    std::cout << impl->AstNodeDumpJSONConst(context, updatedOpaqueTypeNode1) << std::endl;

    impl->AstNodeForEach(Ast, SetRightParent, context);
    impl->AstNodeRebind(context, opaqueTypeNode);
    impl->AstNodeRebind(context, opaqueTypeNode1);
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

    if (!OpaqueTypeNodeTest(context)) {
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

    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND