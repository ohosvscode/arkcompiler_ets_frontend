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
 *   AstNodeDumpJSONConst
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeRebind
 *   AstNodeRecheck
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   ContextState
 *   CreateBinaryExpression
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateIfStatement
 *   CreateNumberLiteral1
 *   DestroyConfig
 *   DestroyContext
 *   IfStatementAlternate
 *   IfStatementAlternateConst
 *   IfStatementConsequent
 *   IfStatementConsequentConst
 *   IfStatementTest
 *   IfStatementTestConst
 *   IsIfStatement
 *   ProceedToState
 *   UpdateIfStatement
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *forOfStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
const array = ['a', 'b', 'c'];
function main(): void {
for (const element of array) {
    let a = 1;
}
})");

static void FindForOfStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsForOfStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindForOfStatementLet);
        return;
    }
    forOfStatement = ast;
}

/*
 *  Test the CreateOfStatement scene contents
 */
es2panda_AstNode *CreateOfStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsForOfStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newElement"));
        es2panda_AstNode *rightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("array"));
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, ident, nullptr);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &declarator, 1);
        es2panda_AstNode *forOfBody = g_impl->ForOfStatementBody(g_ctx, ast);
        es2panda_AstNode *forOfState = g_impl->CreateForOfStatement(g_ctx, variableDecl, rightIdent, forOfBody, true);
        g_impl->AstNodeSetParent(g_ctx, ident, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forOfState);
        g_impl->AstNodeSetParent(g_ctx, rightIdent, forOfState);
        g_impl->AstNodeSetParent(g_ctx, forOfBody, forOfState);
        return forOfState;
    }
    return ast;
}

/*
 *  Test the UpdateOfStatement scene contents
 */
es2panda_AstNode *UpdateOfStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsForOfStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateElement"));
        es2panda_AstNode *rightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("array"));
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, ident, nullptr);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &declarator, 1);
        es2panda_AstNode *forOfBody = g_impl->ForOfStatementBody(g_ctx, ast);
        es2panda_AstNode *forOfState =
            g_impl->UpdateForOfStatement(g_ctx, ast, variableDecl, rightIdent, forOfBody, true);
        g_impl->AstNodeSetParent(g_ctx, ident, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forOfState);
        g_impl->AstNodeSetParent(g_ctx, rightIdent, forOfState);
        g_impl->AstNodeSetParent(g_ctx, forOfBody, forOfState);
        return forOfState;
    }
    return ast;
}

/*
 *  Test the content of the StatsOfStatement scene property
 */
static bool StatsOfStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *forOfLeft = g_impl->ForOfStatementLeft(context, forOfStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, forOfLeft), "var updateElement") != 0) {
        return false;
    }

    const es2panda_AstNode *forOfLeftConst = g_impl->ForOfStatementLeftConst(context, forOfStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(forOfLeftConst)),
               "var updateElement") != 0) {
        return false;
    }

    es2panda_AstNode *forOfRight = g_impl->ForOfStatementRight(context, forOfStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, forOfRight), "array") != 0) {
        return false;
    }

    const es2panda_AstNode *forOfRightConst = g_impl->ForOfStatementRightConst(context, forOfStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(forOfRightConst)), "array") !=
        0) {
        return false;
    }

    es2panda_AstNode *forOfbody = g_impl->ForOfStatementBody(context, forOfStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, forOfbody), "let a = 1;") != 0) {
        return false;
    }

    const es2panda_AstNode *forOfbodyConst = g_impl->ForOfStatementBodyConst(context, forOfStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(forOfbodyConst)), "let a = 1;") !=
        0) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateOfStatementHandle,
                                                const_cast<char *>("CreateOfStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindForOfStatementLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("var newElement of array") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateOfStatementHandle,
                                                const_cast<char *>("UpdateOfStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindForOfStatementLet);

    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("var updateElement of array") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    if (!StatsOfStatementHandle(context, ast)) {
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