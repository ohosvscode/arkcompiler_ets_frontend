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
 * CreateImportSpecifier
 * UpdateImportSpecifier
 * ImportSpecifierImported
 * ImportSpecifierImportedConst
 * ImportSpecifierLocal
 * ImportSpecifierLocalConst
 * IsImportSpecifier
 * AstNodeIterateConst
 * AstNodeParent
 * CreateIdentifier1
 * ImportDeclarationSpecifiersConst
 * AllocMemory
 * BlockStatementSetStatements
 * AstNodeSetParent
 * AstNodeForEach
 * AstNodeDumpEtsSrcConst
 * IdentifierNameConst
 * GetImpl
 * CreateConfig
 * CreateContextFromString
 * DestroyConfig
 */

static es2panda_Impl *g_impl = nullptr;
static auto g_source = std::string("import { fun } from './import.ets';");
static es2panda_AstNode *g_importSpecifier = nullptr;
static es2panda_Context *g_ctx = nullptr;
es2panda_AstNode *g_parNode = nullptr;
es2panda_Context *g_newCtx = nullptr;
static es2panda_AstNode *g_defaultParent = nullptr;

void ResetDefault()
{
    g_importSpecifier = nullptr;
    g_defaultParent = nullptr;
}

static void FindImportSpecifier(es2panda_AstNode *ast)
{
    if (!g_impl->IsImportSpecifier(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindImportSpecifier);
        return;
    }
    const es2panda_AstNode *local = g_impl->ImportSpecifierLocalConst(g_ctx, ast);
    const char *localName = g_impl->IdentifierNameConst(g_ctx, const_cast<es2panda_AstNode *>(local));
    if (localName != nullptr && std::string(localName) == "fun") {
        g_importSpecifier = ast;
    } else {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindImportSpecifier);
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

static bool VeritySrcInAst(const std::string &astETSStr)
{
    if (!IsKeyInStr(astETSStr, "import { CA as CA, CB as CB }")) {
        std::cerr << "Updated import specifier node (CA) not found in AST!" << std::endl;
        return false;
    }

    if (IsKeyInStr(astETSStr, "import { fun }")) {
        std::cerr << "Old import specifier node (fun) still found in AST!" << std::endl;
        return false;
    }
    return true;
}

static bool CreateAndUpdateImportSpecifiers(es2panda_Context *context, es2panda_AstNode *Ast)
{
    ResetDefault();
    g_impl->AstNodeIterateConst(context, Ast, FindImportSpecifier);
    if (g_importSpecifier == nullptr) {
        std::cerr << "Failed to find import specifier!" << std::endl;
        return false;
    }
    g_defaultParent = g_impl->AstNodeParent(context, g_importSpecifier);
    if (g_defaultParent == nullptr) {
        return false;
    }
    es2panda_AstNode *newImportedForUpdate = g_impl->CreateIdentifier1(context, const_cast<char *>("CA"));
    if (newImportedForUpdate == nullptr) {
        return false;
    }
    es2panda_AstNode *updatedImportSpecifier =
        g_impl->UpdateImportSpecifier(context, g_importSpecifier, newImportedForUpdate, newImportedForUpdate);
    if (updatedImportSpecifier == nullptr) {
        return false;
    }
    es2panda_AstNode *newImportedForNew = g_impl->CreateIdentifier1(context, const_cast<char *>("CB"));
    if (newImportedForNew == nullptr) {
        return false;
    }
    es2panda_AstNode *newImportSpecifier = g_impl->CreateImportSpecifier(context, newImportedForNew, newImportedForNew);
    if (newImportSpecifier == nullptr) {
        return false;
    }
    size_t declaratorLen = 0;
    es2panda_AstNode **declarators = g_impl->ImportDeclarationSpecifiersConst(g_ctx, g_defaultParent, &declaratorLen);
    es2panda_AstNode **newDeclarators =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(context, declaratorLen + 2, sizeof(es2panda_AstNode *)));
    for (size_t i = 0; i < declaratorLen; i++) {
        if (declarators[i] == g_importSpecifier) {
            newDeclarators[i] = updatedImportSpecifier;
        } else {
            newDeclarators[i] = declarators[i];
        }
    }
    newDeclarators[declaratorLen] = newImportSpecifier;
    g_impl->BlockStatementSetStatements(context, g_defaultParent, newDeclarators, declaratorLen + 1);
    g_impl->AstNodeSetParent(context, newImportSpecifier, g_defaultParent);
    g_impl->AstNodeSetParent(context, updatedImportSpecifier, g_defaultParent);
    g_impl->AstNodeForEach(Ast, SetRightParent, context);
    return true;
}

static bool VerifyImportSpecifierAndAST(es2panda_Context *context, es2panda_AstNode *Ast)
{
    es2panda_AstNode *updatedImportSpecifier = g_impl->UpdateImportSpecifier(context, g_importSpecifier,
        g_impl->CreateIdentifier1(context, const_cast<char *>("CA")),
        g_impl->CreateIdentifier1(context, const_cast<char *>("CA")));
    if (g_impl->ImportSpecifierImported(context, updatedImportSpecifier) !=
        const_cast<es2panda_AstNode *>(g_impl->ImportSpecifierImportedConst(context, updatedImportSpecifier))) {
        return false;
    }
    if (g_impl->ImportSpecifierLocal(context, updatedImportSpecifier) !=
        const_cast<es2panda_AstNode *>(g_impl->ImportSpecifierLocalConst(context, updatedImportSpecifier))) {
        return false;
    }
    std::string astJsonStr = g_impl->AstNodeDumpEtsSrcConst(context, Ast);
    return VeritySrcInAst(astJsonStr);
}

/*
 * Test import specifier declaration
 * alter "import { fun } from './import.ets';" to "import { CA as CA, CB as CB } from './import.ets';"
 */
static bool HandleImportSpecifierDeclaration(es2panda_Context *context, es2panda_AstNode *Ast)
{
    if (!CreateAndUpdateImportSpecifiers(context, Ast)) {
        return false;
    }
    return VerifyImportSpecifierAndAST(context, Ast);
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, HandleImportSpecifierDeclaration);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND