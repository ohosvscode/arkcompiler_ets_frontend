/**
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
 *   CreateIdentifier1
 *   CreateNumberLiteral1
 *   CreateTSEnumMember
 *   CreateTSEnumMember1
 *   DestroyConfig
 *   IsTSEnumMember
 *   TSEnumMemberInit
 *   TSEnumMemberInitConst
 *   TSEnumMemberIsGeneratedConst
 *   TSEnumMemberKey
 *   TSEnumMemberKeyConst
 *   UpdateTSEnumMember
 *   UpdateTSEnumMember1
 */

static std::string source = R"(
    enum E { X = 1 };
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *enumMember = nullptr;

static void FindTSEnumMember(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSEnumMember(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSEnumMember);
        return;
    }
    enumMember = ast;
}

es2panda_AstNode *TraverseTSEnumMemberCreate(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumMember(ast)) {
        es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Y"));
        es2panda_AstNode *init = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *newEnumMember = g_impl->CreateTSEnumMember(g_ctx, key, init);
        g_impl->AstNodeSetParent(g_ctx, key, newEnumMember);
        g_impl->AstNodeSetParent(g_ctx, init, newEnumMember);
        return newEnumMember;
    }
    return ast;
}

es2panda_AstNode *TraverseTSEnumMemberUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumMember(ast)) {
        es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Z"));
        es2panda_AstNode *init = g_impl->CreateNumberLiteral1(g_ctx, 3);
        es2panda_AstNode *updateEnumMember = g_impl->UpdateTSEnumMember(g_ctx, ast, key, init);
        g_impl->AstNodeSetParent(g_ctx, key, updateEnumMember);
        g_impl->AstNodeSetParent(g_ctx, init, updateEnumMember);
        return updateEnumMember;
    }
    return ast;
}

es2panda_AstNode *TraverseTSEnumMemberCreate1(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumMember(ast)) {
        es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Y"));
        es2panda_AstNode *init = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *newEnumMember = g_impl->CreateTSEnumMember1(g_ctx, key, init, true);
        g_impl->AstNodeSetParent(g_ctx, key, newEnumMember);
        g_impl->AstNodeSetParent(g_ctx, init, newEnumMember);
        return newEnumMember;
    }
    return ast;
}

es2panda_AstNode *TraverseTSEnumMemberUpdate1(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumMember(ast)) {
        es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Z"));
        es2panda_AstNode *init = g_impl->CreateNumberLiteral1(g_ctx, 3);
        es2panda_AstNode *updateEnumMember = g_impl->UpdateTSEnumMember1(g_ctx, ast, key, init, true);
        g_impl->AstNodeSetParent(g_ctx, key, updateEnumMember);
        g_impl->AstNodeSetParent(g_ctx, init, updateEnumMember);
        return updateEnumMember;
    }
    return ast;
}

static bool GetTSEnumMemberValue(es2panda_Context *context)
{
    es2panda_AstNode *key = g_impl->TSEnumMemberKey(context, enumMember);
    const es2panda_AstNode *keyConst = g_impl->TSEnumMemberKeyConst(context, enumMember);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, key), "Z") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(keyConst)), "Z") == 0)) {
        return false;
    }
    es2panda_AstNode *init = g_impl->TSEnumMemberInit(context, enumMember);
    const es2panda_AstNode *initConst = g_impl->TSEnumMemberInitConst(context, enumMember);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, init), "3") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(initConst)), "3") == 0)) {
        return false;
    }
    if (!g_impl->TSEnumMemberIsGeneratedConst(context, enumMember)) {
        return false;
    }
    return true;
}

/*
 *  Test the create and update of TS enum member.
 *  Create TS enum member with Y = 2
 *  Update TS enum member is changed to Z = 3
 */
static bool TSEnumMemberHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSEnumMember);
    if (enumMember == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseTSEnumMemberCreate,
                                                const_cast<char *>("TraverseTSEnumMemberCreate"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("Y = 2") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseTSEnumMemberUpdate,
                                                const_cast<char *>("TraverseTSEnumMemberUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("Z = 3") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseTSEnumMemberCreate1,
                                                const_cast<char *>("TraverseTSEnumMemberCreate1"));
    std::string create1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1.find("Y = 2") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseTSEnumMemberUpdate1,
                                                const_cast<char *>("TraverseTSEnumMemberUpdate1"));
    std::string update1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update1.find("Z = 3") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindTSEnumMember);
    if (!GetTSEnumMemberValue(context)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, TSEnumMemberHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
