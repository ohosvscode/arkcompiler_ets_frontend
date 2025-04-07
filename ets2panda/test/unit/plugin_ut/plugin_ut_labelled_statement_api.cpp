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
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateBlockStatement
 *   CreateBooleanLiteral
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateLabelledStatement
 *   CreateNumberLiteral1
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   CreateWhileStatement
 *   DestroyConfig
 *   IsLabelledStatement
 *   LabelledStatementBodyConst
 *   LabelledStatementGetReferencedStatementConst
 *   LabelledStatementIdent
 *   LabelledStatementIdentConst
 *   UpdateLabelledStatement
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *labelledStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
    loop: while (true) {
        let a = 5;
    }
}
)");

static void FindLabelledStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsLabelledStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);
        return;
    }
    labelledStatement = ast;
}

/*
 *  Test the CreateLabelledStatement scene contents
 */
es2panda_AstNode *CreateLabelledStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsLabelledStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newLoop"));
        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *number = g_impl->CreateNumberLiteral1(g_ctx, 5);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, number);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

        es2panda_AstNode *blockState = g_impl->CreateBlockStatement(g_ctx, &variableDecl, 1);
        es2panda_AstNode *booleanLiteral = g_impl->CreateBooleanLiteral(g_ctx, true);
        es2panda_AstNode *whileState = g_impl->CreateWhileStatement(g_ctx, booleanLiteral, blockState);
        es2panda_AstNode *labelledState = g_impl->CreateLabelledStatement(g_ctx, ident, whileState);

        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, number, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, blockState);
        g_impl->AstNodeSetParent(g_ctx, booleanLiteral, whileState);
        g_impl->AstNodeSetParent(g_ctx, blockState, whileState);
        g_impl->AstNodeSetParent(g_ctx, whileState, labelledState);
        return labelledState;
    }
    return ast;
}

/*
 *  Test the UpdateLabelledStatement scene contents
 */
es2panda_AstNode *UpdateLabelledStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsLabelledStatement(ast)) {
        es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateLoop"));
        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *number = g_impl->CreateNumberLiteral1(g_ctx, 5);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, number);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);

        es2panda_AstNode *blockState = g_impl->CreateBlockStatement(g_ctx, &variableDecl, 1);
        es2panda_AstNode *booleanLiteral = g_impl->CreateBooleanLiteral(g_ctx, true);
        es2panda_AstNode *whileState = g_impl->CreateWhileStatement(g_ctx, booleanLiteral, blockState);
        es2panda_AstNode *labelledState = g_impl->UpdateLabelledStatement(g_ctx, ast, ident, whileState);

        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, number, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, blockState);
        g_impl->AstNodeSetParent(g_ctx, booleanLiteral, whileState);
        g_impl->AstNodeSetParent(g_ctx, blockState, whileState);
        g_impl->AstNodeSetParent(g_ctx, whileState, labelledState);
        return labelledState;
    }
    return ast;
}
/*
 *  Test the content of the StatsLabelledStatement scene property
 */
static bool StatsLabelledStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *ident = g_impl->LabelledStatementIdent(context, labelledStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, ident), "updateLoop") != 0) {
        return false;
    }

    const es2panda_AstNode *identConst = g_impl->LabelledStatementIdentConst(context, labelledStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(identConst)), "updateLoop") !=
        0) {
        return false;
    }

    const es2panda_AstNode *bodyConst = g_impl->LabelledStatementBodyConst(context, labelledStatement);
    std::string bodyStr(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(bodyConst)));
    if (bodyStr.find("while (true)") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    const es2panda_AstNode *referencedStatementConst =
        g_impl->LabelledStatementGetReferencedStatementConst(context, labelledStatement);
    std::string referStr(
        g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(referencedStatementConst)));
    if (referStr.find("while (true)") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateLabelledStatementHandle,
                                                const_cast<char *>("CreateLabelledStatementHandle"));
    g_impl->AstNodeIterateConst(context, ast, FindLabelledStatementLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("newLoop:") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateLabelledStatementHandle,
                                                const_cast<char *>("UpdateLabelledStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);

    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("updateLoop:") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    if (!StatsLabelledStatementHandle(context, ast)) {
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