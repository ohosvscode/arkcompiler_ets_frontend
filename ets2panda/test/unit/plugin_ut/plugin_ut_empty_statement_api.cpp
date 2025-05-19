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
 * CreateEmptyStatement
 * CreateForUpdateStatement
 * CreateIdentifier1
 * CreateNumberLiteral1
 * CreateVariableDeclaration
 * CreateVariableDeclarator1
 * DestroyConfig
 * IsEmptyStatement
 * IsForUpdateStatement
 * UpdateEmptyStatement
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;
es2panda_AstNode *emptyStatement = nullptr;

static auto source = std::string(R"(
for (let i = 0;;);
)");

static void FindEmptyStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsEmptyStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindEmptyStatementLet);
        return;
    }
    emptyStatement = ast;
}

es2panda_AstNode *CreateEmptyStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsForUpdateStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *number = g_impl->CreateNumberLiteral1(g_ctx, 1);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, ident, number);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
        es2panda_AstNode *emptyState = g_impl->CreateEmptyStatement(g_ctx);

        es2panda_AstNode *forUpdateState =
            g_impl->CreateForUpdateStatement(g_ctx, variableDecl, nullptr, nullptr, emptyState);
        g_impl->AstNodeSetParent(g_ctx, ident, declarator);
        g_impl->AstNodeSetParent(g_ctx, number, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forUpdateState);
        g_impl->AstNodeSetParent(g_ctx, emptyState, forUpdateState);
        return forUpdateState;
    }
    return ast;
}

es2panda_AstNode *UpdateEmptyStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsForUpdateStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *number = g_impl->CreateNumberLiteral1(g_ctx, 2);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, ident, number);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
        es2panda_AstNode *emptyState = g_impl->UpdateEmptyStatement(g_ctx, ast);

        es2panda_AstNode *forUpdateState =
            g_impl->CreateForUpdateStatement(g_ctx, variableDecl, nullptr, nullptr, emptyState);
        g_impl->AstNodeSetParent(g_ctx, ident, declarator);
        g_impl->AstNodeSetParent(g_ctx, number, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forUpdateState);
        g_impl->AstNodeSetParent(g_ctx, emptyState, forUpdateState);
        return forUpdateState;
    }
    return ast;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateEmptyStatementHandle,
                                                const_cast<char *>("CreateEmptyStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindEmptyStatementLet);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("for (let a = 1;;)") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateEmptyStatementHandle,
                                                const_cast<char *>("UpdateEmptyStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindEmptyStatementLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("for (let a = 2;;)") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, Handle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND