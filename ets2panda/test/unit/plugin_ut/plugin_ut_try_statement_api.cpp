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
/**
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeDumpJSONConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateBlockStatement
 *   CreateCatchClause
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateNumberLiteral1
 *   CreateTryStatement
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   IsTryStatement
 *   TryStatementBlockConst
 *   TryStatementCatchClausesConst
 *   TryStatementFinallyBlockConst
 *   TryStatementFinallyCanCompleteNormallyConst
 *   TryStatementHasDefaultCatchClauseConst
 *   TryStatementHasFinalizerConst
 *   TryStatementSetFinallyCanCompleteNormally
 *   UpdateTryStatement
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *tryStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
    try {
        let a = 5;
    } catch (e) {
        let b = 5;
    } finally {
        let c = 5;
    }
})");

static void FindTryStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsTryStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTryStatementLet);
        return;
    }
    tryStatement = ast;
}

/*
 *  Test the CreateTryStatement scene contents
 */
es2panda_AstNode *CreateTryStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsTryStatement(ast)) {
        es2panda_AstNode *blockIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *blockInit = g_impl->CreateNumberLiteral1(g_ctx, 10);
        auto blockDeclarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, blockIdent, blockInit);
        es2panda_AstNode *blockVariableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &blockDeclarator, 1);
        es2panda_AstNode *blockBlockState = g_impl->CreateBlockStatement(g_ctx, &blockVariableDecl, 1);
        es2panda_AstNode *handerIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *handerInit = g_impl->CreateNumberLiteral1(g_ctx, 10);
        auto handerDeclarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, handerIdent, handerInit);
        es2panda_AstNode *handerVariableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &handerDeclarator, 1);
        es2panda_AstNode *handerBlockState = g_impl->CreateBlockStatement(g_ctx, &handerVariableDecl, 1);
        es2panda_AstNode *catchIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("x"));
        es2panda_AstNode *catchClause = g_impl->CreateCatchClause(g_ctx, catchIdent, handerBlockState);
        es2panda_AstNode *finalizerIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("c"));
        es2panda_AstNode *finalizerInit = g_impl->CreateNumberLiteral1(g_ctx, 10);
        auto finalizerDeclarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, finalizerIdent, finalizerInit);
        es2panda_AstNode *finalizerVariableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &finalizerDeclarator, 1);
        es2panda_AstNode *finalizerBlockState = g_impl->CreateBlockStatement(g_ctx, &finalizerVariableDecl, 1);
        es2panda_AstNode *tryState = g_impl->CreateTryStatement(g_ctx, blockBlockState, &catchClause, 1,
                                                                finalizerBlockState, nullptr, 0, nullptr, 0);

        g_impl->AstNodeSetParent(g_ctx, blockIdent, blockDeclarator);
        g_impl->AstNodeSetParent(g_ctx, blockInit, blockDeclarator);
        g_impl->AstNodeSetParent(g_ctx, blockDeclarator, blockVariableDecl);
        g_impl->AstNodeSetParent(g_ctx, blockVariableDecl, blockBlockState);
        g_impl->AstNodeSetParent(g_ctx, handerIdent, handerDeclarator);
        g_impl->AstNodeSetParent(g_ctx, handerInit, handerDeclarator);
        g_impl->AstNodeSetParent(g_ctx, handerDeclarator, handerVariableDecl);
        g_impl->AstNodeSetParent(g_ctx, handerVariableDecl, handerBlockState);
        g_impl->AstNodeSetParent(g_ctx, catchIdent, catchClause);
        g_impl->AstNodeSetParent(g_ctx, handerBlockState, catchClause);
        g_impl->AstNodeSetParent(g_ctx, finalizerIdent, finalizerDeclarator);
        g_impl->AstNodeSetParent(g_ctx, finalizerInit, finalizerDeclarator);
        g_impl->AstNodeSetParent(g_ctx, finalizerDeclarator, finalizerVariableDecl);
        g_impl->AstNodeSetParent(g_ctx, finalizerVariableDecl, finalizerBlockState);
        g_impl->AstNodeSetParent(g_ctx, blockBlockState, tryState);
        g_impl->AstNodeSetParent(g_ctx, catchClause, tryState);
        g_impl->AstNodeSetParent(g_ctx, finalizerBlockState, tryState);
        return tryState;
    }
    return ast;
}

/*
 *  Test the UpdateTryStatement scene contents
 */
es2panda_AstNode *UpdateTryStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsTryStatement(ast)) {
        es2panda_AstNode *blockIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
        es2panda_AstNode *blockInit = g_impl->CreateNumberLiteral1(g_ctx, 10);
        auto blockDeclarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, blockIdent, blockInit);
        es2panda_AstNode *blockVariableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &blockDeclarator, 1);
        es2panda_AstNode *blockBlockState = g_impl->CreateBlockStatement(g_ctx, &blockVariableDecl, 1);
        es2panda_AstNode *handerIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *handerInit = g_impl->CreateNumberLiteral1(g_ctx, 10);
        auto handerDeclarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, handerIdent, handerInit);
        es2panda_AstNode *handerVariableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &handerDeclarator, 1);
        es2panda_AstNode *handerBlockState = g_impl->CreateBlockStatement(g_ctx, &handerVariableDecl, 1);
        es2panda_AstNode *catchIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("j"));
        es2panda_AstNode *catchClause = g_impl->CreateCatchClause(g_ctx, catchIdent, handerBlockState);
        es2panda_AstNode *finalizerIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("c"));
        es2panda_AstNode *finalizerInit = g_impl->CreateNumberLiteral1(g_ctx, 10);
        auto finalizerDeclarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, finalizerIdent, finalizerInit);
        es2panda_AstNode *finalizerVariableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &finalizerDeclarator, 1);
        es2panda_AstNode *finalizerBlockState = g_impl->CreateBlockStatement(g_ctx, &finalizerVariableDecl, 1);
        es2panda_AstNode *tryState = g_impl->UpdateTryStatement(g_ctx, ast, blockBlockState, &catchClause, 1,
                                                                finalizerBlockState, nullptr, 0, nullptr, 0);

        g_impl->AstNodeSetParent(g_ctx, blockIdent, blockDeclarator);
        g_impl->AstNodeSetParent(g_ctx, blockInit, blockDeclarator);
        g_impl->AstNodeSetParent(g_ctx, blockDeclarator, blockVariableDecl);
        g_impl->AstNodeSetParent(g_ctx, blockVariableDecl, blockBlockState);
        g_impl->AstNodeSetParent(g_ctx, handerIdent, handerDeclarator);
        g_impl->AstNodeSetParent(g_ctx, handerInit, handerDeclarator);
        g_impl->AstNodeSetParent(g_ctx, handerDeclarator, handerVariableDecl);
        g_impl->AstNodeSetParent(g_ctx, handerVariableDecl, handerBlockState);
        g_impl->AstNodeSetParent(g_ctx, catchIdent, catchClause);
        g_impl->AstNodeSetParent(g_ctx, handerBlockState, catchClause);
        g_impl->AstNodeSetParent(g_ctx, finalizerIdent, finalizerDeclarator);
        g_impl->AstNodeSetParent(g_ctx, finalizerInit, finalizerDeclarator);
        g_impl->AstNodeSetParent(g_ctx, finalizerDeclarator, finalizerVariableDecl);
        g_impl->AstNodeSetParent(g_ctx, finalizerVariableDecl, finalizerBlockState);
        g_impl->AstNodeSetParent(g_ctx, blockBlockState, tryState);
        g_impl->AstNodeSetParent(g_ctx, catchClause, tryState);
        g_impl->AstNodeSetParent(g_ctx, finalizerBlockState, tryState);
        return tryState;
    }
    return ast;
}

/*
 *  Test the content of the StatsTryStatement scene property
 */
static bool StatsTryStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *block = g_impl->TryStatementBlockConst(context, tryStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, block), "let a = 10;") != 0) {
        return false;
    }

    size_t len = 1;
    es2panda_AstNode **consequentConst = g_impl->TryStatementCatchClausesConst(context, tryStatement, &len);
    std::string conseStr(g_impl->AstNodeDumpEtsSrcConst(context, *consequentConst));
    if (conseStr.find("(j)") == std::string::npos) {
        std::cout << "Fail to find catch statement value." << std::endl;
        return false;
    }

    es2panda_AstNode *finallyBlock = g_impl->TryStatementFinallyBlockConst(context, tryStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, finallyBlock), "let c = 10;") != 0) {
        return false;
    }

    if (!g_impl->TryStatementHasFinalizerConst(context, tryStatement)) {
        return false;
    }

    if (!g_impl->TryStatementHasDefaultCatchClauseConst(context, tryStatement)) {
        return false;
    }

    g_impl->TryStatementSetFinallyCanCompleteNormally(context, tryStatement, true);
    if (!g_impl->TryStatementFinallyCanCompleteNormallyConst(context, tryStatement)) {
        return false;
    }

    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateTryStatementHandle,
                                                const_cast<char *>("CreateTryStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTryStatementLet);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("catch (x)") == std::string::npos) {
        std::cout << "Fail to find create statement value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateTryStatementHandle,
                                                const_cast<char *>("UpdateTryStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTryStatementLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("catch (j)") == std::string::npos) {
        std::cout << "Fail to find update statement value." << std::endl;
        return false;
    }

    if (!StatsTryStatementHandle(context, ast)) {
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