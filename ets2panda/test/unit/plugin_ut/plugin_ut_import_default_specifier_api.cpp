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
 *   es2panda_AstNode *(*CreateImportDefaultSpecifier)(es2panda_Context *context, es2panda_AstNode *local);
 *   es2panda_AstNode *(*UpdateImportDefaultSpecifier)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                     es2panda_AstNode *local);
 *   const es2panda_AstNode *(*ImportDefaultSpecifierLocalConst)(es2panda_Context *context,
 *                                                               es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ImportDefaultSpecifierLocal)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ProgramAst)(es2panda_Program *program);
 *   es2panda_Program *(*ContextProgram)(es2panda_Context *context);
 *   char *(*AstNodeDumpJSONConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_Context *(*CreateContextFromString)(es2panda_Config *config, const char *source, char const *file_name);
 *   es2panda_Context *(*ProceedToState)(es2panda_Context *context, es2panda_ContextState state);
 *   es2panda_ContextState (*ContextState)(es2panda_Context *context);
 *   es2panda_Config *(*CreateConfig)(int argc, char const *const *argv);
 *   void (*DestroyConfig)(es2panda_Config *config);
 *   void (*AstNodeSetParent)(es2panda_Context *context, es2panda_AstNode *classInstance, es2panda_AstNode *parent);
 *   void (*AstNodeIterateConst)(es2panda_Context *context, es2panda_AstNode *classInstance, NodeTraverser cb);
 *   void (*AstNodeForEach)(es2panda_AstNode *ast, void(*func)(es2panda_AstNode *, void *), void *arg);
 *   es2panda_AstNode *(*CreateIdentifier1)(es2panda_Context *context, char *name);
 *   bool (*IsImportDefaultSpecifier)(es2panda_AstNode *ast);
 */
static es2panda_Impl *impl = nullptr;
static auto source = std::string("import { foo, A } from '../plugin/export.sts';");
static es2panda_AstNode *importDefaultSpecifier = nullptr;
static es2panda_Context *ctx = nullptr;
es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindImportDefaultSpecifier(es2panda_AstNode *ast)
{
    if (!impl->IsImportDefaultSpecifier(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindImportDefaultSpecifier);
        return;
    }
    importDefaultSpecifier = ast;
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
 *  Test import default specifier declaration
 */
static bool ImportDefaultSpecifierHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;
    impl->AstNodeIterateConst(context, Ast, FindImportDefaultSpecifier);

    if (importDefaultSpecifier == nullptr) {
        auto ident = impl->CreateIdentifier1(context, const_cast<char *>("defaultExport"));
        importDefaultSpecifier = impl->CreateImportDefaultSpecifier(context, ident);
    }

    const es2panda_AstNode *localConst = impl->ImportDefaultSpecifierLocalConst(context, importDefaultSpecifier);
    if (localConst == nullptr) {
        std::cout << "Fail to import default specifier local declaration." << std::endl;
        return false;
    }

    impl->ImportDefaultSpecifierLocal(context, importDefaultSpecifier);
    auto newLocal = impl->CreateIdentifier1(context, const_cast<char *>("newDefaultExport"));
    es2panda_AstNode *updateNode = impl->UpdateImportDefaultSpecifier(context, importDefaultSpecifier, newLocal);
    if (!updateNode) {
        std::cout << "Fail to update import default specifier delaration." << std::endl;
        return false;
    }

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
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);
    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!ImportDefaultSpecifierHandle(context)) {
        std::cerr << "Fail to execute on AfterBind phase." << std::endl;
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