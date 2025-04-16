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
#include <cstring>
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN
/*
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateConfig
 *   CreateContextFromString
 *   CreateExportSpecifier
 *   CreateIdentifier1
 *   DestroyConfig
 *   ExportSpecifierExportedConst
 *   ExportSpecifierLocalConst
 *   IsExportSpecifier
 *   UpdateExportSpecifier
 */

static std::string source = R"(
function func(): number {
    return 2;
}
function newFunc(): number {
    return 2;
}
export { func };
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *exportSpecifier = nullptr;

static void FindExportSpecifier(es2panda_AstNode *ast)
{
    if (!g_impl->IsExportSpecifier(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindExportSpecifier);
        return;
    }
    exportSpecifier = ast;
}

es2panda_AstNode *TraverseExportSpecifierCreate(es2panda_AstNode *ast)
{
    if (g_impl->IsExportSpecifier(ast)) {
        es2panda_AstNode *local = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("func"));
        es2panda_AstNode *exported = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("func"));
        es2panda_AstNode *newExportSpecifier = g_impl->CreateExportSpecifier(g_ctx, local, exported);
        g_impl->AstNodeSetParent(g_ctx, local, newExportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, exported, newExportSpecifier);
        return newExportSpecifier;
    }
    return ast;
}

es2panda_AstNode *TraverseExportSpecifierUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsExportSpecifier(ast)) {
        es2panda_AstNode *local = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newFunc"));
        es2panda_AstNode *exported = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newFunc"));
        es2panda_AstNode *updateExportSpecifier = g_impl->UpdateExportSpecifier(g_ctx, ast, local, exported);
        g_impl->AstNodeSetParent(g_ctx, local, updateExportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, exported, updateExportSpecifier);
        return updateExportSpecifier;
    }
    return ast;
}

static bool ExportSpecifierHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindExportSpecifier);
    if (exportSpecifier == nullptr) {
        std::cerr << "Failed to find export specifier!" << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseExportSpecifierCreate,
                                                const_cast<char *>("TraverseExportSpecifierCreate"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("func as func") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindExportSpecifier);
    const es2panda_AstNode *local = g_impl->ExportSpecifierLocalConst(context, exportSpecifier);
    const es2panda_AstNode *exported = g_impl->ExportSpecifierExportedConst(context, exportSpecifier);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(local)), "func") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(exported)), "func") == 0)) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseExportSpecifierUpdate,
                                                const_cast<char *>("TraverseExportSpecifierUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("newFunc as newFunc") == std::string::npos) {
        return false;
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

    g_impl = GetImpl();

    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = g_impl->CreateConfig(argc - 1, args);

    g_ctx = g_impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ExportSpecifierHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND