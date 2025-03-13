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
 * es2panda_AstNode *(*CreateExportDefaultDeclaration)(es2panda_Context *context, es2panda_AstNode *decl, bool
 * exportEquals); es2panda_AstNode *(*UpdateExportDefaultDeclaration)(es2panda_Context *context, es2panda_AstNode
 * *original, es2panda_AstNode *decl, bool exportEquals); es2panda_AstNode
 * *(*ExportDefaultDeclarationDecl)(es2panda_Context *context, es2panda_AstNode *classInstance); const es2panda_AstNode
 * *(*ExportDefaultDeclarationDeclConst)(es2panda_Context *context, es2panda_AstNode *classInstance); bool
 * (*ExportDefaultDeclarationIsExportEqualsConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 * bool (*IsExportDefaultDeclaration)(es2panda_AstNode *ast);
 * es2panda_AstNode *(*CreateFunctionDeclaration)(es2panda_Context *context, es2panda_AstNode *func, es2panda_AstNode
 * **annotations, size_t annotationsLen, bool isAnonymous); void (*AstNodeIterateConst)(es2panda_Context *context,
 * es2panda_AstNode *classInstance, NodeTraverser cb); char *(*AstNodeDumpJSONConst)(es2panda_Context *context,
 * es2panda_AstNode *classInstance); es2panda_AstNode *(*ProgramAst)(es2panda_Program *program); es2panda_Program
 * *(*ContextProgram)(es2panda_Context *context); es2panda_Config *(*CreateConfig)(int argc, char const *const *argv);
 * es2panda_Context *(*CreateContextFromString)(es2panda_Config *config, const char *source, char const *file_name);
 * es2panda_Context *(*ProceedToState)(es2panda_Context *context, es2panda_ContextState state);
 * es2panda_ContextState (*ContextState)(es2panda_Context *context);
 * void (*DestroyConfig)(es2panda_Config *config);
 */
static es2panda_Impl *impl = nullptr;

static auto source = std::string(R"(
    export function foo() : int {
        return 2;
    }

    export class A {
        foo() : int {
            return 2;
        }
        b: int = 2
    }
)");

static es2panda_AstNode *exportDefaultDecl = nullptr;
static es2panda_Context *ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindExportDefaultDeclaration(es2panda_AstNode *ast)
{
    if (ast == nullptr) {
        return;
    }
    if (!impl->IsExportDefaultDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindExportDefaultDeclaration);
        return;
    }
    exportDefaultDecl = ast;
}

static void changeParent(es2panda_AstNode *child)
{
    if (child != nullptr && newCtx != nullptr && parNode != nullptr) {
        impl->AstNodeSetParent(newCtx, child, parNode);
    }
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    if (context != nullptr && node != nullptr) {
        newCtx = context;
        parNode = node;
        impl->AstNodeIterateConst(context, node, changeParent);
    }
}

static bool ExportDefaultDeclarationHandle(es2panda_Context *context)
{
    auto program = impl->ContextProgram(context);
    if (program == nullptr) {
        return false;
    }
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    if (Ast == nullptr) {
        return false;
    }
    ctx = context;
    impl->AstNodeIterateConst(context, Ast, FindExportDefaultDeclaration);
    if (exportDefaultDecl == nullptr) {
        return false;
    }
    es2panda_AstNode *returnStatement = impl->CreateReturnStatement(context);
    es2panda_AstNode **statements = new es2panda_AstNode *[1];
    statements[0] = returnStatement;
    size_t statementsLen = 1;

    es2panda_AstNode *funcBody = impl->CreateBlockStatement(context, statements, statementsLen);
    delete[] statements;

    es2panda_AstNode *newDecl = impl->CreateFunctionDeclaration(context, funcBody, nullptr, 0, false);
    if (newDecl == nullptr) {
        return false;
    }

    impl->CreateExportDefaultDeclaration(context, newDecl, false);
    auto updatedExportDefaultDecl = impl->UpdateExportDefaultDeclaration(context, exportDefaultDecl, newDecl, false);
    impl->ExportDefaultDeclarationDecl(context, updatedExportDefaultDecl);
    impl->ExportDefaultDeclarationDeclConst(context, updatedExportDefaultDecl);
    impl->ExportDefaultDeclarationIsExportEqualsConst(context, updatedExportDefaultDecl);
    impl->AstNodeForEach(Ast, SetRightParent, context);
    if (updatedExportDefaultDecl != nullptr) {
        impl->AstNodeRebind(context, updatedExportDefaultDecl);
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
    impl = GetImpl();

    const char **args = const_cast<const char **>(&(argv[1]));
    std::cout << args << std::endl;
    auto config = impl->CreateConfig(argc - 1, args);
    if (config == nullptr) {
        std::cerr << "FAILED TO CREATE CONFIG" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    ExportDefaultDeclarationHandle(context);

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