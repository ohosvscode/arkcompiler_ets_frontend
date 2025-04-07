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
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/* *
 * Covered C API List:
 * CreateImportDefaultSpecifier
 * UpdateImportDefaultSpecifier
 * ImportDefaultSpecifierLocalConst
 * ImportDefaultSpecifierLocal
 * IsImportDefaultSpecifier
 * CreateIdentifier1
 * AstNodeSetParent
 * ProgramAst
 * ContextProgram
 * AstNodeTransformChildrenRecursively
 * AstNodeDumpEtsSrcConst
 * IdentifierNameConst
 * AstNodeIterateConst
 * GetImpl
 * CreateConfig
 * CreateContextFromString
 * Test
 * DestroyConfig
 */
static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_importDefaultSpecifier = nullptr;
static auto g_source = std::string("import A from './import.ets';");

enum ENUM_OPERATOR {
    OPERATOR_NONE = 0,
    OPERATOR_CREATE,
    OPERATOR_UPDATE,
};

static ENUM_OPERATOR g_label = OPERATOR_NONE;
static void FindImportDefaultSpecifier(es2panda_AstNode *ast)
{
    if (!g_impl->IsImportDefaultSpecifier(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindImportDefaultSpecifier);
        return;
    }
    const es2panda_AstNode *localNameNode = g_impl->ImportDefaultSpecifierLocalConst(g_ctx, ast);
    if (localNameNode != nullptr) {
        const char *localName = g_impl->IdentifierNameConst(g_ctx, const_cast<es2panda_AstNode *>(localNameNode));
        if (localName != nullptr && std::string(localName) == "A") {
            g_importDefaultSpecifier = ast;
            return;
        }
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindImportDefaultSpecifier);
}

/*
 * Test import default specifier CAPIs besides create and update
 */
static bool Check(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    const es2panda_AstNode *constLocal = g_impl->ImportDefaultSpecifierLocalConst(context, g_importDefaultSpecifier);
    if (constLocal == nullptr) {
        std::cerr << "Failed to get import default specifier local using ImportDefaultSpecifierLocalConst!"
                  << std::endl;
        return false;
    }
    es2panda_AstNode *local = g_impl->ImportDefaultSpecifierLocal(context, g_importDefaultSpecifier);
    if (local == nullptr) {
        std::cerr << "Failed to get import default specifier local using ImportDefaultSpecifierLocal!" << std::endl;
        return false;
    }
    return true;
}

es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsImportDefaultSpecifier(ast)) {
        if (g_label == OPERATOR_CREATE) {
            // create and replace
            es2panda_AstNode *bLocal = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("CA"));
            es2panda_AstNode *newImportDefaultSpecifier = g_impl->CreateImportDefaultSpecifier(g_ctx, bLocal);
            g_impl->AstNodeSetParent(g_ctx, bLocal, newImportDefaultSpecifier);
            return newImportDefaultSpecifier;
        } else if (g_label == OPERATOR_UPDATE) {
            // update
            es2panda_AstNode *cLocal = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("CB"));
            es2panda_AstNode *newImportDefaultSpecifier = g_impl->UpdateImportDefaultSpecifier(g_ctx, ast, cLocal);
            g_impl->AstNodeSetParent(g_ctx, cLocal, newImportDefaultSpecifier);
            return newImportDefaultSpecifier;
        }
    }

    return ast;
}

/*
 * test create import default specifier
 * "import A from './import.ets;" is changed to "import B from './import.ets;"
 */
static bool CreateImportDefaultSpecifierHandle(es2panda_AstNode *ast)
{
    g_label = OPERATOR_CREATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr(R"(import CA from "./import.ets")");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to create import default specifier." << std::endl;
        return false;
    }
    return true;
}

/*
 * update import default specifier
 * "import CA from './import.ets;" is changed to "import CB from './import.ets;"
 */
static bool UpdateImportDefaultSpecifierHandle(es2panda_AstNode *ast)
{
    if (!g_importDefaultSpecifier) {
        std::cerr << "g_importDefaultSpecifier not found!" << std::endl;
        return false;
    }
    g_label = OPERATOR_UPDATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));

    std::string expectedStr(R"(import CB from "./import.ets")");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to update import default specifier." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

static bool ImportDefaultSpecifierHandler(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindImportDefaultSpecifier);
    if (!g_importDefaultSpecifier) {
        std::cerr << "g_importDefaultSpecifier not found!" << std::endl;
        return false;
    }
    if (!Check(context, ast)) {
        return false;
    }
    if (!CreateImportDefaultSpecifierHandle(ast)) {
        return false;
    }
    if (!UpdateImportDefaultSpecifierHandle(ast)) {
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

    g_ctx = g_impl->CreateContextFromString(config, g_source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ImportDefaultSpecifierHandler);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
