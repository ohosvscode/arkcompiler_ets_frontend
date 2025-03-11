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
 * es2panda_AstNode *(*CreateImportSpecifier)(es2panda_Context *context, es2panda_AstNode *imported, es2panda_AstNode
 * *local); es2panda_AstNode *(*UpdateImportSpecifier)(es2panda_Context *context, es2panda_AstNode *original,
 * es2panda_AstNode *imported, es2panda_AstNode *local); es2panda_AstNode *(*ImportSpecifierImported)(es2panda_Context
 * *context, es2panda_AstNode *classInstance); const es2panda_AstNode *(*ImportSpecifierImportedConst)(es2panda_Context
 * *context, es2panda_AstNode *classInstance); es2panda_AstNode *(*ImportSpecifierLocal)(es2panda_Context *context,
 * es2panda_AstNode *classInstance); const es2panda_AstNode *(*ImportSpecifierLocalConst)(es2panda_Context *context,
 * es2panda_AstNode *classInstance); es2panda_AstNode *(*CreateIdentifier1)(es2panda_Context *context, char *name);
 * es2panda_AstNode *(*ProgramAst)(es2panda_Program *program);
 * es2panda_Program *(*ContextProgram)(es2panda_Context *context);
 * char *(*AstNodeDumpJSONConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 * es2panda_Context *(*CreateContextFromString)(es2panda_Config *config, const char *source, char const *file_name);
 * es2panda_Context *(*ProceedToState)(es2panda_Context *context, es2panda_ContextState state);
 * es2panda_ContextState (*ContextState)(es2panda_Context *context);
 * es2panda_Config *(*CreateConfig)(int argc, char const *const *argv);
 * void (*DestroyConfig)(es2panda_Config *config);
 * void (*AstNodeSetParent)(es2panda_Context *context, es2panda_AstNode *classInstance, es2panda_AstNode *parent);
 * void (*AstNodeIterateConst)(es2panda_Context *context, es2panda_AstNode *classInstance, NodeTraverser cb);
 * void (*AstNodeForEach)(es2panda_AstNode *ast, void (*func)(es2panda_AstNode *, void *), void *arg);
 * es2panda_Scope *(*AstNodeRebind)(es2panda_Context *ctx, es2panda_AstNode *node);
 */
static es2panda_Impl *impl = nullptr;

static auto source = std::string("import { foo } from '../plugin/export.sts';");

static es2panda_AstNode *importSpecifier = nullptr;
static es2panda_Context *ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindImportSpecifier(es2panda_AstNode *ast)
{
    if (!impl->IsImportSpecifier(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindImportSpecifier);
        return;
    }
    importSpecifier = ast;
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

static bool ImportSpecifierHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    if (Ast == nullptr) {
        return false;
    }
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindImportSpecifier);
    if (importSpecifier == nullptr) {
        return false;
    }

    auto imported = impl->ImportSpecifierImported(context, importSpecifier);
    if (imported != nullptr) {
        std::cout << "Imported identifier JSON: " << impl->AstNodeDumpJSONConst(context, imported) << std::endl;
    }

    const es2panda_AstNode *constImported = impl->ImportSpecifierImportedConst(context, importSpecifier);
    if (constImported != nullptr) {
        std::cout << "Const Imported identifier JSON: " <<
            impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(constImported)) << std::endl;
    }

    auto local = impl->ImportSpecifierLocal(context, importSpecifier);
    if (local != nullptr) {
        std::cout << "Local identifier JSON: " << impl->AstNodeDumpJSONConst(context, local) << std::endl;
    }

    const es2panda_AstNode *constLocal = impl->ImportSpecifierLocalConst(context, importSpecifier);
    if (constLocal != nullptr) {
        std::cout << "Const Local identifier JSON: " <<
            impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(constLocal)) << std::endl;
    }

    std::string newImportedName = "newImported";
    auto *memForNewImportedName = static_cast<char *>(std::malloc(newImportedName.size() + 1));
    std::copy_n(newImportedName.c_str(), newImportedName.size() + 1, memForNewImportedName);
    es2panda_AstNode *newImported = impl->CreateIdentifier1(context, memForNewImportedName);

    std::string newLocalName = "newLocal";
    auto *memForNewLocalName = static_cast<char *>(std::malloc(newLocalName.size() + 1));
    std::copy_n(newLocalName.c_str(), newLocalName.size() + 1, memForNewLocalName);
    es2panda_AstNode *newLocal = impl->CreateIdentifier1(context, memForNewLocalName);
    auto newImportSpecifier = impl->CreateImportSpecifier(context, newImported, newLocal);
    if (newImportSpecifier != nullptr) {
        std::cout << "New Import Specifier JSON: " << impl->AstNodeDumpJSONConst(context, newImportSpecifier) <<
            std::endl;
    }

    auto updatedImportSpecifier = impl->UpdateImportSpecifier(context, importSpecifier, newImported, newLocal);
    impl->AstNodeForEach(Ast, SetRightParent, context);
    impl->AstNodeRebind(context, updatedImportSpecifier);

    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;

    std::free(memForNewImportedName);
    std::free(memForNewLocalName);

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
        return 1;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!ImportSpecifierHandle(context)) {
        std::cerr << "FAILED TO execute on AfterBind phase" << std::endl;
        return 1;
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
        return 1;
    }

    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND