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
 * CreateImportNamespaceSpecifier
 * UpdateImportNamespaceSpecifier
 * ImportNamespaceSpecifierLocal
 * ImportNamespaceSpecifierLocalConst
 * CreateContextFromString
 * CreateConfig
 * DestroyConfig
 * AstNodeSetParent
 * AstNodeIterateConst
 * AstNodeForEach
 * CreateIdentifier1
 * AstNodeParent
 * IsImportNamespaceSpecifier
 * ImportDeclarationSpecifiersConst
 * BlockStatementSetStatements
 * AstNodeDumpEtsSrcConst
 * IdentifierNameConst
 */
static es2panda_Impl *g_impl = nullptr;
static auto g_source = std::string(R"(import * as NS from '../plugin/export.ets';)");
static es2panda_AstNode *g_importNamespaceSpecifier = nullptr;
static es2panda_AstNode *g_namespaceParent = nullptr;
es2panda_AstNode *g_parNode = nullptr;
es2panda_Context *g_newCtx = nullptr;
static es2panda_Context *g_ctx = nullptr;

void ResetNamespace()
{
    g_importNamespaceSpecifier = nullptr;
    g_namespaceParent = nullptr;
}

static void FindImportNamespaceSpecifier(es2panda_AstNode *ast)
{
    g_importNamespaceSpecifier = nullptr;
    if (!g_impl->IsImportNamespaceSpecifier(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindImportNamespaceSpecifier);
        return;
    }
    const es2panda_AstNode *local = g_impl->ImportNamespaceSpecifierLocalConst(g_ctx, ast);
    const char *localName = g_impl->IdentifierNameConst(g_ctx, const_cast<es2panda_AstNode *>(local));
    if (localName != nullptr && std::string(localName) == "NS") {
        g_importNamespaceSpecifier = ast;
    } else {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindImportNamespaceSpecifier);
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

void UpdateNamespaceSpecifier(es2panda_Context *context, es2panda_AstNode *Ast, es2panda_AstNode **newDeclarators,
                              size_t declaratorLen, es2panda_AstNode *newImportNamespaceSpecifier,
                              es2panda_AstNode *updatedImportNamespaceSpecifier)
{
    g_impl->BlockStatementSetStatements(context, g_namespaceParent, newDeclarators, declaratorLen);
    g_impl->AstNodeSetParent(context, newImportNamespaceSpecifier, g_namespaceParent);
    g_impl->AstNodeSetParent(context, updatedImportNamespaceSpecifier, g_namespaceParent);
    g_impl->AstNodeForEach(Ast, SetRightParent, context);
}

static bool IsKeyInStr(const std::string &str, const std::string &key)
{
    return str.find(key) != std::string::npos;
}

static bool VeritySrcInAst(const std::string &astETSStr)
{
    if (!IsKeyInStr(astETSStr, "* as newNS")) {
        std::cerr << "Updated import namespace specifier node not found in AST!" << std::endl;
        return false;
    }
    if (!IsKeyInStr(astETSStr, "* as extraNS")) {
        std::cerr << "Newly added import namespace specifier node not found in AST!" << std::endl;
        return false;
    }
    if (IsKeyInStr(astETSStr, "* as NS")) {
        std::cerr << "Old import namespace specifier node still found in AST!" << std::endl;
        return false;
    }
    return true;
}

/*
 * Test import name specifier declaration
 * alter "import * as NS from '../plugin/export.ets';" to
 * "import {* as newNS,* as extraNS} from '../plugin/export.ets';"
 */

static bool ImportNamespaceSpecifierHandle(es2panda_Context *context, es2panda_AstNode *Ast)
{
    ResetNamespace();
    g_impl->AstNodeIterateConst(context, Ast, FindImportNamespaceSpecifier);
    if (g_importNamespaceSpecifier == nullptr) {
        std::cerr << "Failed to find import namespace specifier!" << std::endl;
        return false;
    }
    g_namespaceParent = g_impl->AstNodeParent(context, g_importNamespaceSpecifier);
    es2panda_AstNode *newLocalForUpdate = g_impl->CreateIdentifier1(context, const_cast<char *>("newNS"));
    if (newLocalForUpdate == nullptr) {
        return false;
    }
    es2panda_AstNode *updatedImportNamespaceSpecifier =
        g_impl->UpdateImportNamespaceSpecifier(context, g_importNamespaceSpecifier, newLocalForUpdate);
    if (updatedImportNamespaceSpecifier == nullptr) {
        return false;
    }
    es2panda_AstNode *newLocalForNew = g_impl->CreateIdentifier1(context, const_cast<char *>("extraNS"));
    if (newLocalForNew == nullptr) {
        return false;
    }
    es2panda_AstNode *newImportNamespaceSpecifier = g_impl->CreateImportNamespaceSpecifier(context, newLocalForNew);
    if (newImportNamespaceSpecifier == nullptr) {
        return false;
    }
    if (g_impl->ImportNamespaceSpecifierLocalConst(g_ctx, newImportNamespaceSpecifier) !=
        g_impl->ImportNamespaceSpecifierLocal(g_ctx, newImportNamespaceSpecifier)) {
        return false;
    }
    size_t declaratorLen = 0;
    es2panda_AstNode **declarators = g_impl->ImportDeclarationSpecifiersConst(g_ctx, g_namespaceParent, &declaratorLen);
    es2panda_AstNode **newDeclarators =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(context, declaratorLen + 2, sizeof(es2panda_AstNode *)));
    for (size_t i = 0; i < declaratorLen; i++) {
        if (declarators[i] == g_importNamespaceSpecifier) {
            newDeclarators[i] = updatedImportNamespaceSpecifier;
        } else {
            newDeclarators[i] = declarators[i];
        }
    }
    newDeclarators[declaratorLen] = newImportNamespaceSpecifier;
    UpdateNamespaceSpecifier(context, Ast, newDeclarators, declaratorLen + 1, newImportNamespaceSpecifier,
                             updatedImportNamespaceSpecifier);
    std::string astETSStr = g_impl->AstNodeDumpEtsSrcConst(context, Ast);
    return VeritySrcInAst(astETSStr);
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ImportNamespaceSpecifierHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND