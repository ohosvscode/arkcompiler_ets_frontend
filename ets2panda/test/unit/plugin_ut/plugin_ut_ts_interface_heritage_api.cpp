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
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeSetParent
 * AstNodeTransformChildrenRecursively
 * CreateConfig
 * CreateContextFromString
 * CreateETSTypeReference
 * CreateETSTypeReferencePart1
 * CreateIdentifier1
 * CreateTSInterfaceHeritage
 * DestroyConfig
 * IsTSInterfaceHeritage
 * TSInterfaceHeritageExpr
 * TSInterfaceHeritageExprConst
 * UpdateTSInterfaceHeritage
 */

static std::string source = R"(
interface Control {
    state: number
}

interface MyControl {
    state: string
}

interface SelectableControl extends Control {
  select(): void
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *interfaceHeritage = nullptr;

static void FindTSInterfaceHeritage(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSInterfaceHeritage(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSInterfaceHeritage);
        return;
    }
    interfaceHeritage = ast;
}

es2panda_AstNode *TraverseTSInterfaceHeritageCreate(es2panda_AstNode *ast)
{
    if (g_impl->IsTSInterfaceHeritage(ast)) {
        es2panda_AstNode *arg1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Control"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, arg1);
        es2panda_AstNode *typeReference = g_impl->CreateETSTypeReference(g_ctx, part1);
        es2panda_AstNode *newInterfaceHeritage = g_impl->CreateTSInterfaceHeritage(g_ctx, typeReference);
        g_impl->AstNodeSetParent(g_ctx, arg1, part1);
        g_impl->AstNodeSetParent(g_ctx, part1, typeReference);
        g_impl->AstNodeSetParent(g_ctx, typeReference, newInterfaceHeritage);
        return newInterfaceHeritage;
    }
    return ast;
}

es2panda_AstNode *TraverseTSInterfaceHeritageUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsTSInterfaceHeritage(ast)) {
        es2panda_AstNode *arg1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("MyControl"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, arg1);
        es2panda_AstNode *typeReference = g_impl->CreateETSTypeReference(g_ctx, part1);
        es2panda_AstNode *updateInterfaceHeritage = g_impl->UpdateTSInterfaceHeritage(g_ctx, ast, typeReference);
        g_impl->AstNodeSetParent(g_ctx, arg1, part1);
        g_impl->AstNodeSetParent(g_ctx, part1, typeReference);
        g_impl->AstNodeSetParent(g_ctx, typeReference, updateInterfaceHeritage);
        return updateInterfaceHeritage;
    }
    return ast;
}

static bool TypeHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSInterfaceHeritage);
    if (interfaceHeritage == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseTSInterfaceHeritageCreate,
                                                const_cast<char *>("TraverseTSInterfaceHeritageCreate"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("extends Control") == std::string::npos) {
        std::cout << "Fail to find create TSInterfaceHeritage value." << std::endl;
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindTSInterfaceHeritage);
    es2panda_AstNode *expr = g_impl->TSInterfaceHeritageExpr(context, interfaceHeritage);
    const es2panda_AstNode *expr1 = g_impl->TSInterfaceHeritageExprConst(context, interfaceHeritage);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, expr), "Control") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(expr1)), "Control") == 0)) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TraverseTSInterfaceHeritageUpdate,
                                                const_cast<char *>("TraverseTSInterfaceHeritageUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("extends MyControl") == std::string::npos) {
        std::cout << "Fail to find update TSInterfaceHeritage value." << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, TypeHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
