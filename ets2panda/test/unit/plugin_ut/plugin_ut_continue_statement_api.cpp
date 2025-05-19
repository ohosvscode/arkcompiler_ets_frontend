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
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   ContinueStatementIdent
 *   ContinueStatementIdentConst
 *   ContinueStatementSetTarget
 *   ContinueStatementTargetConst
 *   CreateBinaryExpression
 *   CreateBlockStatement
 *   CreateConfig
 *   CreateContextFromString
 *   CreateContinueStatement1
 *   CreateForOfStatement
 *   CreateIdentifier1
 *   CreateIfStatement
 *   CreateLabelledStatement
 *   CreateNumberLiteral1
 *   CreateVariableDeclaration
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   IsContinueStatement
 *   IsLabelledStatement
 *   UpdateContinueStatement1
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *continueStatement = nullptr;
static es2panda_AstNode *labelledStatement = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
let a: int[] = [1, 2, 3];
function main(): void {
    loop: for (let v of a) {
        if (v == 2) continue loop;
    }
}
)");

static void FindContinueStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsContinueStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindContinueStatementLet);
        return;
    }
    continueStatement = ast;
}

static void FindLabelledStatementLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsLabelledStatement(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);
        return;
    }
    labelledStatement = ast;
}

/*
 *  Test the CreateContinueStatement scene contents
 */
es2panda_AstNode *CreateContinueStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsLabelledStatement(ast)) {
        es2panda_AstNode *labelledIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newLoop"));
        es2panda_AstNode *rightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));

        es2panda_AstNode *value = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("v"));
        es2panda_AstNode *zero = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *testBinary =
            g_impl->CreateBinaryExpression(g_ctx, value, zero, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_EQUAL);
        es2panda_AstNode *continueState = g_impl->CreateContinueStatement(g_ctx);
        es2panda_AstNode *ifState = g_impl->CreateIfStatement(g_ctx, testBinary, continueState, nullptr);
        es2panda_AstNode *blockstate = g_impl->CreateBlockStatement(g_ctx, &ifState, 1);

        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, value, nullptr);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &declarator, 1);

        es2panda_AstNode *forOfstate = g_impl->CreateForOfStatement(g_ctx, variableDecl, rightIdent, blockstate, false);
        auto labelledstate = g_impl->CreateLabelledStatement(g_ctx, labelledIdent, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, value, testBinary);
        g_impl->AstNodeSetParent(g_ctx, zero, testBinary);
        g_impl->AstNodeSetParent(g_ctx, continueState, ifState);
        g_impl->AstNodeSetParent(g_ctx, testBinary, ifState);
        g_impl->AstNodeSetParent(g_ctx, ifState, blockstate);
        g_impl->AstNodeSetParent(g_ctx, value, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, rightIdent, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, blockstate, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, labelledIdent, labelledstate);
        g_impl->AstNodeSetParent(g_ctx, forOfstate, labelledstate);
        return labelledstate;
    }
    return ast;
}

/*
 *  Test the CreateContinueStatement1 scene contents
 */
es2panda_AstNode *CreateContinueStatement1Handle(es2panda_AstNode *ast)
{
    if (g_impl->IsLabelledStatement(ast)) {
        es2panda_AstNode *breakIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newLoop"));
        es2panda_AstNode *labelledIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newLoop"));
        es2panda_AstNode *rightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));

        es2panda_AstNode *value = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("v"));
        es2panda_AstNode *zero = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *testBinary =
            g_impl->CreateBinaryExpression(g_ctx, value, zero, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_EQUAL);
        es2panda_AstNode *continueState = g_impl->CreateContinueStatement1(g_ctx, breakIdent);
        es2panda_AstNode *ifState = g_impl->CreateIfStatement(g_ctx, testBinary, continueState, nullptr);
        es2panda_AstNode *blockstate = g_impl->CreateBlockStatement(g_ctx, &ifState, 1);

        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, value, nullptr);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &declarator, 1);

        es2panda_AstNode *forOfstate = g_impl->CreateForOfStatement(g_ctx, variableDecl, rightIdent, blockstate, false);
        auto labelledstate = g_impl->CreateLabelledStatement(g_ctx, labelledIdent, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, value, testBinary);
        g_impl->AstNodeSetParent(g_ctx, zero, testBinary);
        g_impl->AstNodeSetParent(g_ctx, breakIdent, continueState);
        g_impl->AstNodeSetParent(g_ctx, continueState, ifState);
        g_impl->AstNodeSetParent(g_ctx, testBinary, ifState);
        g_impl->AstNodeSetParent(g_ctx, ifState, blockstate);
        g_impl->AstNodeSetParent(g_ctx, value, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, rightIdent, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, blockstate, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, labelledIdent, labelledstate);
        g_impl->AstNodeSetParent(g_ctx, forOfstate, labelledstate);
        return labelledstate;
    }
    return ast;
}

/*
 *  Test the UpdateContinueStatement scene contents
 */
es2panda_AstNode *UpdateContinueStatementHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsLabelledStatement(ast)) {
        es2panda_AstNode *labelledIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdateLoop"));
        es2panda_AstNode *rightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));

        es2panda_AstNode *value = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("v"));
        es2panda_AstNode *zero = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *testBinary =
            g_impl->CreateBinaryExpression(g_ctx, value, zero, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_EQUAL);
        es2panda_AstNode *continueState = g_impl->UpdateContinueStatement(g_ctx, ast);
        es2panda_AstNode *ifState = g_impl->CreateIfStatement(g_ctx, testBinary, continueState, nullptr);
        es2panda_AstNode *blockstate = g_impl->CreateBlockStatement(g_ctx, &ifState, 1);

        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, value, nullptr);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &declarator, 1);

        es2panda_AstNode *forOfstate = g_impl->CreateForOfStatement(g_ctx, variableDecl, rightIdent, blockstate, false);
        auto labelledstate = g_impl->CreateLabelledStatement(g_ctx, labelledIdent, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, value, testBinary);
        g_impl->AstNodeSetParent(g_ctx, zero, testBinary);
        g_impl->AstNodeSetParent(g_ctx, continueState, ifState);
        g_impl->AstNodeSetParent(g_ctx, testBinary, ifState);
        g_impl->AstNodeSetParent(g_ctx, ifState, blockstate);
        g_impl->AstNodeSetParent(g_ctx, value, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, rightIdent, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, blockstate, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, labelledIdent, labelledstate);
        g_impl->AstNodeSetParent(g_ctx, forOfstate, labelledstate);
        return labelledstate;
    }
    return ast;
}

/*
 *  Test the UpdateContinueStatement1 scene contents
 */
es2panda_AstNode *UpdateContinueStatement1Handle(es2panda_AstNode *ast)
{
    if (g_impl->IsLabelledStatement(ast)) {
        es2panda_AstNode *breakIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdateLoop"));
        es2panda_AstNode *labelledIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdateLoop"));
        es2panda_AstNode *rightIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));

        es2panda_AstNode *value = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("v"));
        es2panda_AstNode *zero = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *testBinary =
            g_impl->CreateBinaryExpression(g_ctx, value, zero, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_EQUAL);
        es2panda_AstNode *continueState = g_impl->UpdateContinueStatement1(g_ctx, ast, breakIdent);
        es2panda_AstNode *ifState = g_impl->CreateIfStatement(g_ctx, testBinary, continueState, nullptr);
        es2panda_AstNode *blockstate = g_impl->CreateBlockStatement(g_ctx, &ifState, 1);

        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, value, nullptr);
        es2panda_AstNode *variableDecl = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_VAR, &declarator, 1);

        es2panda_AstNode *forOfstate = g_impl->CreateForOfStatement(g_ctx, variableDecl, rightIdent, blockstate, false);
        auto labelledstate = g_impl->CreateLabelledStatement(g_ctx, labelledIdent, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, value, testBinary);
        g_impl->AstNodeSetParent(g_ctx, zero, testBinary);
        g_impl->AstNodeSetParent(g_ctx, breakIdent, continueState);
        g_impl->AstNodeSetParent(g_ctx, continueState, ifState);
        g_impl->AstNodeSetParent(g_ctx, testBinary, ifState);
        g_impl->AstNodeSetParent(g_ctx, ifState, blockstate);
        g_impl->AstNodeSetParent(g_ctx, value, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, variableDecl);
        g_impl->AstNodeSetParent(g_ctx, variableDecl, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, rightIdent, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, blockstate, forOfstate);
        g_impl->AstNodeSetParent(g_ctx, labelledIdent, labelledstate);
        g_impl->AstNodeSetParent(g_ctx, forOfstate, labelledstate);
        return labelledstate;
    }
    return ast;
}

/*
 *  Test the content of the StatsContinueStatement scene property
 */
static bool StatsContinueStatementHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    const es2panda_AstNode *identConst = g_impl->ContinueStatementIdentConst(context, continueStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(identConst)), "UpdateLoop") !=
        0) {
        return false;
    }

    es2panda_AstNode *ident = g_impl->ContinueStatementIdent(context, continueStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, ident), "UpdateLoop") != 0) {
        return false;
    }

    es2panda_AstNode *target = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("bb"));
    g_impl->ContinueStatementSetTarget(context, continueStatement, target);
    const es2panda_AstNode *consequent = g_impl->ContinueStatementTargetConst(context, continueStatement);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(consequent)), "bb") != 0) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateContinueStatementHandle,
                                                const_cast<char *>("CreateContinueStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindContinueStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("newLoop:") == std::string::npos) {
        std::cout << "Fail to find create statement value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateContinueStatement1Handle,
                                                const_cast<char *>("CreateContinueStatement1Handle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindContinueStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);

    std::string create1Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1Str.find("newLoop:") == std::string::npos) {
        std::cout << "Fail to find create statement value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateContinueStatementHandle,
                                                const_cast<char *>("UpdateContinueStatementHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindContinueStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);

    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("UpdateLoop:") == std::string::npos) {
        std::cout << "Fail to find update statement value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateContinueStatement1Handle,
                                                const_cast<char *>("UpdateContinueStatement1Handle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindContinueStatementLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindLabelledStatementLet);

    std::string update1Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update1Str.find("UpdateLoop:") == std::string::npos) {
        std::cout << "Fail to find update statement value." << std::endl;
        return false;
    }

    if (!StatsContinueStatementHandle(context, ast)) {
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