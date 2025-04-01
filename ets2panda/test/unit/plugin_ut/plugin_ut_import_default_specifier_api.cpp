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
 * CreateImportDefaultSpecifier
 * UpdateImportDefaultSpecifier
 * ImportDefaultSpecifierLocal
 * ImportDefaultSpecifierLocalConst
 * AstNodeDumpEtsSrcConst
 * CreateContextFromString
 * CreateConfig
 * DestroyConfig
 * AstNodeSetParent
 * AstNodeIterateConst
 * AstNodeForEach
 * CreateIdentifier1
 * IsImportDefaultSpecifier
 * AstNodeParent
 * ImportDeclarationSpecifiersConst
 * BlockStatementSetStatements
 * IdentifierNameConst
 */
static es2panda_Impl *g_impl = nullptr;
static auto g_source = std::string("import defaultExport from './default_import.ets';");
static es2panda_AstNode *g_importDefaultSpecifier = nullptr;
static es2panda_Context *g_ctx = nullptr;
es2panda_AstNode *g_parNode = nullptr;
es2panda_Context *g_newCtx = nullptr;

static es2panda_AstNode *g_defaultParent = nullptr;

void ResetDefault()
{
    g_importDefaultSpecifier = nullptr;
    g_defaultParent = nullptr;
}

static void FindImportDefaultSpecifier(es2panda_AstNode *ast)
{
    if (!g_impl->IsImportDefaultSpecifier(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindImportDefaultSpecifier);
        return;
    }
    const es2panda_AstNode *local = g_impl->ImportDefaultSpecifierLocalConst(g_ctx, ast);
    const char *localName = g_impl->IdentifierNameConst(g_ctx, const_cast<es2panda_AstNode *>(local));
    if (localName != nullptr && std::string(localName) == "defaultExport") {
        g_importDefaultSpecifier = ast;
    }
    if (g_importDefaultSpecifier == nullptr) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindImportDefaultSpecifier);
    }
}
static void changeParent(es2panda_AstNode *child)
{
    g_impl->AstNodeSetParent(g_newCtx, child, g_parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    g_newCtx = context;
    g_parNode = node;
    g_impl->AstNodeIterateConst(context, node, changeParent);
}

static bool IsKeyInStr(const std::string &str, const std::string &key)
{
    return str.find(key) != std::string::npos;
}
static bool VeritySrcInAst(const std::string &astJsonStr)
{
    if (IsKeyInStr(astJsonStr, "defaultExport")) {
        std::cerr << "Old import default specifier node still found in AST!" << std::endl;
        return false;
    }
    if (!IsKeyInStr(astJsonStr, "newExport")) {
        std::cerr << "Newly added import default specifier node not found in AST!" << std::endl;
        return false;
    }
    if (!IsKeyInStr(astJsonStr, "newDefaultExport")) {
        std::cerr << "Updated import default specifier node not found in AST!" << std::endl;
        return false;
    }

    return true;
}
/*
 * Test import default specifier declaration
 */

static bool ImportDefaultSpecifierHandle(es2panda_Context *context, es2panda_AstNode *Ast)
{
    ResetDefault();
    g_impl->AstNodeIterateConst(context, Ast, FindImportDefaultSpecifier);
    if (g_importDefaultSpecifier == nullptr) {
        return false;
    }
    g_defaultParent = g_impl->AstNodeParent(context, g_importDefaultSpecifier);
    if (g_defaultParent == nullptr) {
        return false;
    }
    es2panda_AstNode *newLocalForUpdate = g_impl->CreateIdentifier1(context, const_cast<char *>("newDefaultExport"));
    es2panda_AstNode *updatedImportDefaultSpecifier =
        g_impl->UpdateImportDefaultSpecifier(context, g_importDefaultSpecifier, newLocalForUpdate);
    if (updatedImportDefaultSpecifier == nullptr) {
        return false;
    }
    es2panda_AstNode *newLocalForNew = g_impl->CreateIdentifier1(context, const_cast<char *>("newExport"));
    es2panda_AstNode *newImportDefaultSpecifier = g_impl->CreateImportDefaultSpecifier(context, newLocalForNew);
    if (newImportDefaultSpecifier == nullptr) {
        return false;
    }
    size_t declaratorLen = 0;
    es2panda_AstNode **declarators = g_impl->ImportDeclarationSpecifiersConst(g_ctx, g_defaultParent, &declaratorLen);
    es2panda_AstNode **newDeclarators =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(context, declaratorLen + 2, sizeof(es2panda_AstNode *)));
    for (size_t i = 0; i < declaratorLen; i++) {
        if (declarators[i] == g_importDefaultSpecifier) {
            newDeclarators[i] = updatedImportDefaultSpecifier;
        } else {
            newDeclarators[i] = declarators[i];
        }
    }
    newDeclarators[declaratorLen] = newImportDefaultSpecifier;
    g_impl->BlockStatementSetStatements(context, g_defaultParent, newDeclarators, declaratorLen + 1);
    g_impl->AstNodeSetParent(context, newImportDefaultSpecifier, g_defaultParent);
    g_impl->AstNodeSetParent(context, updatedImportDefaultSpecifier, g_defaultParent);
    g_impl->AstNodeForEach(Ast, SetRightParent, context);
    std::string astJsonStr = g_impl->AstNodeDumpEtsSrcConst(context, Ast);
    if (g_impl->ImportDefaultSpecifierLocalConst(context, updatedImportDefaultSpecifier) !=
        g_impl->ImportDefaultSpecifierLocal(context, updatedImportDefaultSpecifier)) {
        std::cerr << "ImportDefaultSpecifierLocalConst and ImportDefaultSpecifierLocal are not equal!" << std::endl;
        return false;
    }
    return VeritySrcInAst(astJsonStr);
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
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ImportDefaultSpecifierHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND