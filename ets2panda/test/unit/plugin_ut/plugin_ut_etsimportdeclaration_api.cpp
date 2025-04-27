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
#include <cstring>
#include <cstddef>
#include <iostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 * AstNodeIterateConst
 * CreateConfig
 * CreateContextFromString
 * DestroyConfig
 * ETSImportDeclarationAssemblerName
 * ETSImportDeclarationAssemblerNameConst
 * ETSImportDeclarationDeclPathConst
 * ETSImportDeclarationIsPureDynamicConst
 * ETSImportDeclarationIsValidConst
 * ETSImportDeclarationOhmUrlConst
 * ETSImportDeclarationResolvedSourceConst
 * ETSImportDeclarationSetImportMetadata
 * IsETSImportDeclaration
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *etsImport = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
import {A as A, foo as foo} from "./export.ets"
)");

static void FindETSImportDeclaration(es2panda_AstNode *ast)
{
    if (g_impl->IsETSImportDeclaration(ast)) {
        etsImport = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSImportDeclaration);
}

static bool ETSImportDeclarationHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSImportDeclaration);
    if (etsImport == nullptr) {
        return false;
    }
    char *originalResolved = g_impl->ETSImportDeclarationResolvedSourceConst(g_ctx, etsImport);
    if (!originalResolved) {
        std::cerr << "Fail to get originalResolved." << std::endl;
        return false;
    }

    char *originalDeclPath = g_impl->ETSImportDeclarationDeclPathConst(g_ctx, etsImport);
    if (!originalDeclPath) {
        std::cerr << "Fail to get originalDeclPath." << std::endl;
        return false;
    }

    char *originalOhmUrl = g_impl->ETSImportDeclarationOhmUrlConst(g_ctx, etsImport);
    if (!originalOhmUrl) {
        std::cerr << "Fail to get originalOhmUrl." << std::endl;
        return false;
    }

    g_impl->ETSImportDeclarationSetImportMetadata(g_ctx, etsImport, IMPORT_FLAGS_IMPLICIT_PACKAGE_IMPORT, ID_ETS,
                                                  originalResolved, originalDeclPath, originalOhmUrl);
    if (!g_impl->ETSImportDeclarationIsValidConst(g_ctx, etsImport)) {
        std::cerr << "ETSImportDeclaration is not valid." << std::endl;
        return false;
    }

    if (g_impl->ETSImportDeclarationIsPureDynamicConst(g_ctx, etsImport)) {
        std::cerr << "ETSImportDeclaration is not pure dynamic." << std::endl;
        return false;
    }
    char *resolvedSource = g_impl->ETSImportDeclarationAssemblerName(g_ctx, etsImport);
    if (!resolvedSource) {
        std::cerr << "Fail to get resolvedSource." << std::endl;
        return false;
    }

    const char *resolvedSourceConst = g_impl->ETSImportDeclarationAssemblerNameConst(g_ctx, etsImport);
    if (!resolvedSourceConst) {
        std::cerr << "Fail to get resolvedSourceConst." << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ETSImportDeclarationHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND