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
 * CreateTSEnumDeclaration
 * UpdateTSEnumDeclaration
 * TSEnumDeclarationSetScope
 * TSEnumDeclarationKeyConst
 * TSEnumDeclarationKey
 * TSEnumDeclarationMembersConst
 * TSEnumDeclarationInternalNameConst
 * TSEnumDeclarationSetInternalName
 * TSEnumDeclarationBoxedClassConst
 * TSEnumDeclarationSetBoxedClass
 * TSEnumDeclarationIsConstConst
 * TSEnumDeclarationDecoratorsConst
 * IsTSEnumDeclaration
 * AstNodeIterateConst
 * CreateIdentifier1
 * CreateNumberLiteral
 * CreateTSEnumMember
 * AstNodeSetParent
 * ProgramAst
 * ContextProgram
 * AstNodeTransformChildrenRecursively
 * AstNodeDumpEtsSrcConst
 * CreateConfig
 * CreateContextFromString
 * DestroyConfig
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_enumDeclaration = nullptr;

static auto g_source = std::string("enum Color { Red }");

enum ENUM_OPERATOR { OPERATOR_NONE = 0, OPERATOR_CREATE, OPERATOR_UPDATE };

static ENUM_OPERATOR g_label = OPERATOR_NONE;

static void FindTSEnumDeclaration(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumDeclaration(ast)) {
        g_enumDeclaration = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSEnumDeclaration);
}

/*
 * Test TSEnumDeclaration CAPIs besides create and update
 */
static bool Check(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (g_impl->TSEnumDeclarationKeyConst(context, g_enumDeclaration) !=
        g_impl->TSEnumDeclarationKey(context, g_enumDeclaration)) {
        std::cerr << "TSEnumDeclarationKeyConst and TSEnumDeclarationKey not equal!" << std::endl;
        return false;
    }
    size_t len1;
    if (!g_impl->TSEnumDeclarationMembersConst(context, g_enumDeclaration, &len1)) {
        std::cerr << "TSEnumDeclarationMembersConst failed!" << std::endl;
        return false;
    }

    const char *internalNameConst = g_impl->TSEnumDeclarationInternalNameConst(context, g_enumDeclaration);
    if (internalNameConst == nullptr) {
        std::cerr << "TSEnumDeclarationInternalNameConst returned nullptr!" << std::endl;
        return false;
    }

    es2panda_AstNode *boxedClassConst = g_impl->TSEnumDeclarationBoxedClassConst(context, g_enumDeclaration);
    if (boxedClassConst) {
        std::cerr << "TSEnumDeclarationBoxedClassConst returned is not nullptr!" << std::endl;
        return false;
    }

    bool isConstConst = g_impl->TSEnumDeclarationIsConstConst(context, g_enumDeclaration);
    if (isConstConst) {
        std::cerr << "TSEnumDeclarationIsConstConst returned false!" << std::endl;
        return false;
    }

    size_t decoratorsLen;
    es2panda_AstNode **decoratorsConst =
        g_impl->TSEnumDeclarationDecoratorsConst(context, g_enumDeclaration, &decoratorsLen);
    if (decoratorsConst == nullptr) {
        std::cerr << "TSEnumDeclarationDecoratorsConst returned nullptr!" << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumDeclaration(ast)) {
        if (g_label == OPERATOR_CREATE) {
            es2panda_AstNode *newKey = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("NewColor"));
            es2panda_AstNode *memberId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Blue"));
            es2panda_AstNode *initializer = g_impl->CreateNumberLiteral(g_ctx, 0);
            es2panda_AstNode *member = g_impl->CreateTSEnumMember(g_ctx, memberId, initializer);
            es2panda_AstNode *members[] = {member};
            size_t membersLen = 1;
            bool isConst = false;
            bool isStatic = false;
            bool isDeclare = false;

            es2panda_AstNode *newEnumDeclaration =
                g_impl->CreateTSEnumDeclaration(g_ctx, newKey, members, membersLen, isConst, isStatic, isDeclare);

            g_impl->TSEnumDeclarationSetScope(g_ctx, newEnumDeclaration, nullptr);
            g_impl->TSEnumDeclarationSetInternalName(g_ctx, newEnumDeclaration, const_cast<char *>("InternalNewColor"));
            g_impl->TSEnumDeclarationSetBoxedClass(g_ctx, newEnumDeclaration, nullptr);
            g_impl->AstNodeSetParent(g_ctx, newKey, newEnumDeclaration);
            g_impl->AstNodeSetParent(g_ctx, memberId, member);
            g_impl->AstNodeSetParent(g_ctx, initializer, member);
            g_impl->AstNodeSetParent(g_ctx, member, newEnumDeclaration);

            return newEnumDeclaration;
        } else if (g_label == OPERATOR_UPDATE) {
            es2panda_AstNode *newKey = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdatedColor"));
            es2panda_AstNode *memberId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Green"));
            es2panda_AstNode *initializer = g_impl->CreateNumberLiteral(g_ctx, 0);
            es2panda_AstNode *member = g_impl->CreateTSEnumMember(g_ctx, memberId, initializer);
            es2panda_AstNode *members[] = {member};
            size_t membersLen = 1;
            bool isConst = false;
            bool isStatic = false;
            bool isDeclare = false;

            es2panda_AstNode *newEnumDeclaration =
                g_impl->UpdateTSEnumDeclaration(g_ctx, ast, newKey, members, membersLen, isConst, isStatic, isDeclare);

            g_impl->TSEnumDeclarationSetScope(g_ctx, newEnumDeclaration, nullptr);
            g_impl->TSEnumDeclarationSetInternalName(g_ctx, newEnumDeclaration,
                                                     const_cast<char *>("InternalUpdatedColor"));
            g_impl->TSEnumDeclarationSetBoxedClass(g_ctx, newEnumDeclaration, nullptr);
            g_impl->AstNodeSetParent(g_ctx, newKey, newEnumDeclaration);
            g_impl->AstNodeSetParent(g_ctx, memberId, member);
            g_impl->AstNodeSetParent(g_ctx, initializer, member);
            g_impl->AstNodeSetParent(g_ctx, member, newEnumDeclaration);

            return newEnumDeclaration;
        }
    }

    return ast;
}

/*
 * test create TSEnumDeclaration
 * "enum Color { Red = 0 }"
 * is changed to "enum NewColor { Blue = 0 }"
 */
static bool CreateTSEnumDeclarationHandle(es2panda_AstNode *ast)
{
    g_label = OPERATOR_CREATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("enum NewColor");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to create TSEnumDeclaration." << std::endl;
        return false;
    }
    return true;
}

/*
 * update TSEnumDeclaration
 * "enum NewColor { Blue }" is changed to "enum UpdatedColor { Green }"
 */
static bool UpdateTSEnumDeclarationHandle(es2panda_AstNode *ast)
{
    if (!g_enumDeclaration) {
        std::cerr << "g_enumDeclaration not found!" << std::endl;
        return false;
    }
    g_label = OPERATOR_UPDATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("enum UpdatedColor");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to update TSEnumDeclaration." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

static bool TSEnumDeclarationHandler(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSEnumDeclaration);
    if (!g_enumDeclaration) {
        std::cerr << "g_enumDeclaration not found!" << std::endl;
        return false;
    }
    if (!Check(context, ast)) {
        return false;
    }
    if (!CreateTSEnumDeclarationHandle(ast)) {
        return false;
    }
    if (!UpdateTSEnumDeclarationHandle(ast)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, TSEnumDeclarationHandler);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
