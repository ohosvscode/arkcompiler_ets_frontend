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
 *   es2panda_AstNode *(*CreateExportAllDeclaration)(es2panda_Context *context, es2panda_AstNode *source,
 *                                                   es2panda_AstNode *exported);
 *   es2panda_AstNode *(*UpdateExportAllDeclaration)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                   es2panda_AstNode *source, es2panda_AstNode *exported);
 *   const es2panda_AstNode *(*ExportAllDeclarationSourceConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ExportAllDeclarationExportedConst)(es2panda_Context *context,
 *                                                                es2panda_AstNode *classInstance);
 *   bool (*IsExportAllDeclaration)(es2panda_AstNode *ast);
 *   es2panda_AstNode *(*ProgramAst)(es2panda_Context *context, es2panda_Program *program);
 *   es2panda_Program *(*ContextProgram)(es2panda_Context *context);
 *   es2panda_AstNode *(*CreateIdentifier1)(es2panda_Context *context, char *name);
 *   void (*AstNodeIterateConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                               void (*cb)(es2panda_AstNode *));
 *   es2panda_Context *(*CreateContextFromString)(es2panda_Config *config, const char *source, char const
 *                                                *file_name);
 *   es2panda_Context *(*ProceedToState)(es2panda_Context *context, es2panda_ContextState state);
 *   es2panda_ContextState (*ContextState)(es2panda_Context *context);
 *   es2panda_Config *(*CreateConfig)(int argc, char const *const *argv);
 *   void (*DestroyConfig)(es2panda_Config *config);
 *   void (*CheckForErrors)(const char *phase, es2panda_Context *context);
 *   es2panda_Impl *(*GetImpl)();
 *   void (*AstNodeSetParent)(es2panda_Context *context, es2panda_AstNode *classInstance, es2panda_AstNode *parent);
 *   void (*AstNodeForEach)(es2panda_AstNode *ast, void (*func)(es2panda_AstNode *, void *), void *arg);
 */

static es2panda_Impl *impl = nullptr;
static auto source = std::string("import {A, foo} from '../plugin/export.sts'; function main() {}");
static es2panda_AstNode *exportAllStatement = nullptr;
static es2panda_Context *ctx = nullptr;

void FindExportAll(es2panda_AstNode *ast)
{
    if (impl->IsExportAllDeclaration(ast)) {
        exportAllStatement = ast;
    } else {
        impl->AstNodeIterateConst(ctx, ast, FindExportAll);
    }
}

void changeParent(es2panda_AstNode *child)
{
    impl->AstNodeSetParent(ctx, child, exportAllStatement);
}

void SetRightParent(es2panda_AstNode *node, void *arg)
{
    ctx = static_cast<es2panda_Context *>(arg);
    impl->AstNodeIterateConst(ctx, node, changeParent);
}

/*
 *  Test creating and updating export all declaration
 */
bool ExportAllHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    ctx = context;
    impl->AstNodeIterateConst(context, Ast, FindExportAll);
    es2panda_AstNode *sourceNode = impl->CreateIdentifier1(context, const_cast<char *>("../plugin/import.sts"));
    es2panda_AstNode *exportedNode = impl->CreateIdentifier1(context, const_cast<char *>("*"));

    exportAllStatement = impl->CreateExportAllDeclaration(context, sourceNode, exportedNode);
    if (!exportAllStatement) {
        std::cout << "Fail to create export all declaration." << std::endl;
        return false;
    }

    exportAllStatement = impl->UpdateExportAllDeclaration(context, exportAllStatement, sourceNode, exportedNode);
    if (!exportAllStatement) {
        std::cout << "Fail to update export all declaration." << std::endl;
        return false;
    }

    impl->ProgramSetAst(context, impl->ContextProgram(context), Ast);
    const es2panda_AstNode *updatedSource = impl->ExportAllDeclarationSourceConst(context, exportAllStatement);
    const es2panda_AstNode *updatedExported = impl->ExportAllDeclarationExportedConst(context, exportAllStatement);
    return updatedSource == sourceNode && updatedExported == exportedNode;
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

    if (!ExportAllHandle(context)) {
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