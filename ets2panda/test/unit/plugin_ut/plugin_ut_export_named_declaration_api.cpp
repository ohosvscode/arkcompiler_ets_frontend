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
 * es2panda_AstNode *(*CreateExportNamedDeclaration)(es2panda_Context *context, es2panda_AstNode *source,
 * es2panda_AstNode **specifiers, size_t specifiersLen);
 * es2panda_AstNode *(*UpdateExportNamedDeclaration)(es2panda_Context *context, es2panda_AstNode *original,
 * es2panda_AstNode *source, es2panda_AstNode **specifiers, size_t specifiersLen); es2panda_AstNode
 * *(*CreateExportNamedDeclaration1)(es2panda_Context *context, es2panda_AstNode *decl, es2panda_AstNode **specifiers,
 * size_t specifiersLen);
 * es2panda_AstNode *(*UpdateExportNamedDeclaration1)(es2panda_Context *context, es2panda_AstNode *original,
 * es2panda_AstNode *decl, es2panda_AstNode **specifiers, size_t specifiersLen); es2panda_AstNode
 * *(*CreateExportNamedDeclaration2)(es2panda_Context *context, es2panda_AstNode *decl); es2panda_AstNode
 * *(*UpdateExportNamedDeclaration2)(es2panda_Context *context, es2panda_AstNode *original, es2panda_AstNode *decl);
 * const es2panda_AstNode *(*ExportNamedDeclarationDeclConst)(es2panda_Context *context, es2panda_AstNode
 * *classInstance); const es2panda_AstNode *(*ExportNamedDeclarationSourceConst)(es2panda_Context *context,
 * es2panda_AstNode *classInstance); es2panda_AstNode **(*ExportNamedDeclarationSpecifiersConst)(es2panda_Context
 * *context, es2panda_AstNode *classInstance, size_t *returnTypeLen); bool (*IsExportNamedDeclaration)(es2panda_AstNode
 * *ast); es2panda_AstNode *(*ProgramAst)(es2panda_Program *program); es2panda_Program
 * *(*ContextProgram)(es2panda_Context *context); char *(*AstNodeDumpJSONConst)(es2panda_Context *context,
 * es2panda_AstNode *classInstance); es2panda_Context *(*CreateContextFromString)(es2panda_Config *config, const char
 * *source, char const *file_name); es2panda_Context *(*ProceedToState)(es2panda_Context *context, es2panda_ContextState
 * state); es2panda_ContextState (*ContextState)(es2panda_Context *context); es2panda_Config *(*CreateConfig)(int argc,
 * char const *const *argv); void (*DestroyConfig)(es2panda_Config *config); void (*AstNodeSetParent)(es2panda_Context
 * *context, es2panda_AstNode *classInstance, es2panda_AstNode *parent); void (*AstNodeIterateConst)(es2panda_Context
 * *context, es2panda_AstNode *classInstance, NodeTraverser cb); void (*AstNodeForEach)(es2panda_AstNode *ast, void
 * (*func)(es2panda_AstNode *, void *), void *arg); es2panda_Scope *(*AstNodeRebind)(es2panda_Context *ctx,
 * es2panda_AstNode *node);
 */

static es2panda_Impl *impl = nullptr;

static auto source = std::string(R"(export const foo = 1; export const bar = 2;)");

static es2panda_AstNode *exportNamedDeclaration = nullptr;
static es2panda_Context *ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

es2panda_AstNode *CreateIdentifier(es2panda_Context *context, std::string name)
{
    auto *memForNewLocalName = static_cast<char *>(impl->AllocMemory(context, name.size() + 1, 1));
    if (memForNewLocalName == nullptr) {
        return nullptr;
    }
    std::copy_n(name.c_str(), name.size() + 1, memForNewLocalName);
    return impl->CreateIdentifier1(context, memForNewLocalName);
}

static void FindExportNamedDeclaration(es2panda_AstNode *ast)
{
    if (!impl->IsExportNamedDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindExportNamedDeclaration);
        return;
    }
    exportNamedDeclaration = ast;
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

static bool ExportNamedDeclarationHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindExportNamedDeclaration);
    if (exportNamedDeclaration == nullptr) {
        return false;
    }

    es2panda_AstNode *newSpecifiers[2];
    newSpecifiers[0] = CreateIdentifier(context, "newFoo");
    newSpecifiers[1] = CreateIdentifier(context, "newBar");
    size_t specifiersLen = 2;
    es2panda_AstNode *newSource = CreateIdentifier(context, "../newSource");
    es2panda_AstNode *newDecl = CreateIdentifier(context, "newDecl");
    impl->CreateExportNamedDeclaration(context, newSource, newSpecifiers, specifiersLen);
    auto updatedExportNamedDeclaration =
        impl->UpdateExportNamedDeclaration(context, exportNamedDeclaration, newSource, newSpecifiers, specifiersLen);
    impl->CreateExportNamedDeclaration1(context, newDecl, newSpecifiers, specifiersLen);
    impl->UpdateExportNamedDeclaration1(context, exportNamedDeclaration, newDecl, newSpecifiers, specifiersLen);
    impl->CreateExportNamedDeclaration2(context, newDecl);
    impl->UpdateExportNamedDeclaration2(context, exportNamedDeclaration, newDecl);
    impl->ExportNamedDeclarationDeclConst(context, exportNamedDeclaration);
    impl->ExportNamedDeclarationSourceConst(context, exportNamedDeclaration);
    size_t specifiersLenReturn;
    impl->ExportNamedDeclarationSpecifiersConst(context, exportNamedDeclaration, &specifiersLenReturn);
    impl->AstNodeForEach(Ast, SetRightParent, context);
    impl->AstNodeRebind(context, updatedExportNamedDeclaration);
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

    ExportNamedDeclarationHandle(context);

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