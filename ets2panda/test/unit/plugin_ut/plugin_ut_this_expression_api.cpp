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
#include <iostream>
#include <ostream>
#include <string>
#include <cstring>
#include <string_view>
#include "../plugin/util.h"
#include "os/library_loader.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 * AllocMemory
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeSetParent
 * BlockStatementSetStatements
 * ClassElementKey
 * ClassElementValue
 * ContextProgram
 * CreateAssignmentExpression
 * CreateBlockStatement
 * CreateBooleanLiteral
 * CreateConfig
 * CreateContextFromString
 * CreateExpressionStatement
 * CreateIfStatement
 * CreateMemberExpression
 * CreateNumberLiteral
 * CreateThisExpression
 * DestroyConfig
 * FunctionExpressionFunction
 * IdentifierName
 * IsMethodDefinition
 * ProceedToState
 * ProgramAst
 * ScriptFunctionBody
 * UpdateMethodDefinition
 */

// NOLINTBEGIN
static std::string source = R"(
class A {
    x: int = 1;
    public foo() {
    }
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *fooMethodDefinition = nullptr;

static void FindMethod(es2panda_AstNode *node)
{
    if (!g_impl->IsMethodDefinition(node)) {
        g_impl->AstNodeIterateConst(g_ctx, node, FindMethod);
        return;
    }
    es2panda_AstNode *methodKey = g_impl->ClassElementKey(g_ctx, node);
    auto name = g_impl->IdentifierName(g_ctx, methodKey);
    if (strcmp(name, "foo") != 0) {
        g_impl->AstNodeIterateConst(g_ctx, node, FindMethod);
        return;
    }
    fooMethodDefinition = node;
}

static void CreateThisToMethod()
{
    es2panda_AstNode *thisExpr = g_impl->CreateThisExpression(g_ctx);
    es2panda_AstNode *memberName = CreateIdentifierFromString(g_ctx, "x");
    es2panda_AstNode *memberExpr =
        g_impl->CreateMemberExpression(g_ctx, thisExpr, memberName, MEMBER_EXPRESSION_KIND_NONE, false, false);
    g_impl->AstNodeSetParent(g_ctx, thisExpr, memberExpr);
    g_impl->AstNodeSetParent(g_ctx, memberName, memberExpr);
    es2panda_AstNode *num2 = g_impl->CreateNumberLiteral(g_ctx, 2);

    es2panda_AstNode *assignmentExpr =
        g_impl->CreateAssignmentExpression(g_ctx, memberExpr, num2, TOKEN_TYPE_PUNCTUATOR_SUBSTITUTION);

    g_impl->AstNodeSetParent(g_ctx, memberExpr, assignmentExpr);
    g_impl->AstNodeSetParent(g_ctx, num2, assignmentExpr);
    es2panda_AstNode *assignStat = g_impl->CreateExpressionStatement(g_ctx, assignmentExpr);
    g_impl->AstNodeSetParent(g_ctx, assignmentExpr, assignStat);
    es2panda_AstNode **assginStatements =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
    assginStatements[0] = assignStat;
    es2panda_AstNode *blockStmt = g_impl->CreateBlockStatement(g_ctx, assginStatements, 1);
    g_impl->AstNodeSetParent(g_ctx, assignStat, blockStmt);
    es2panda_AstNode *boolLit = g_impl->CreateBooleanLiteral(g_ctx, true);
    es2panda_AstNode *ifStmt = g_impl->CreateIfStatement(g_ctx, boolLit, blockStmt, nullptr);

    g_impl->AstNodeSetParent(g_ctx, boolLit, ifStmt);
    g_impl->AstNodeSetParent(g_ctx, blockStmt, ifStmt);

    es2panda_AstNode *methodValue = g_impl->ClassElementValue(g_ctx, fooMethodDefinition);
    es2panda_AstNode *func = g_impl->FunctionExpressionFunction(g_ctx, methodValue);
    es2panda_AstNode *body = g_impl->ScriptFunctionBody(g_ctx, func);
    es2panda_AstNode **newStatements =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
    newStatements[0] = ifStmt;
    g_impl->BlockStatementSetStatements(g_ctx, body, newStatements, 1);
    g_impl->AstNodeSetParent(g_ctx, ifStmt, body);
}

static void UpdateThisToMethod()
{
    es2panda_AstNode *programNode = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    es2panda_AstNode *thisExpr = g_impl->UpdateThisExpression(g_ctx, programNode);
    es2panda_AstNode *memberName = CreateIdentifierFromString(g_ctx, "x");
    es2panda_AstNode *memberExpr =
        g_impl->CreateMemberExpression(g_ctx, thisExpr, memberName, MEMBER_EXPRESSION_KIND_NONE, false, false);
    g_impl->AstNodeSetParent(g_ctx, thisExpr, memberExpr);
    g_impl->AstNodeSetParent(g_ctx, memberName, memberExpr);
    es2panda_AstNode *num2 = g_impl->CreateNumberLiteral(g_ctx, 5);

    es2panda_AstNode *assignmentExpr =
        g_impl->CreateAssignmentExpression(g_ctx, memberExpr, num2, TOKEN_TYPE_PUNCTUATOR_SUBSTITUTION);

    g_impl->AstNodeSetParent(g_ctx, memberExpr, assignmentExpr);
    g_impl->AstNodeSetParent(g_ctx, num2, assignmentExpr);
    es2panda_AstNode *assignStat = g_impl->CreateExpressionStatement(g_ctx, assignmentExpr);
    g_impl->AstNodeSetParent(g_ctx, assignmentExpr, assignStat);
    es2panda_AstNode **assginStatements =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
    assginStatements[0] = assignStat;
    es2panda_AstNode *blockStmt = g_impl->CreateBlockStatement(g_ctx, assginStatements, 1);
    g_impl->AstNodeSetParent(g_ctx, assignStat, blockStmt);
    es2panda_AstNode *boolLit = g_impl->CreateBooleanLiteral(g_ctx, true);
    es2panda_AstNode *ifStmt = g_impl->CreateIfStatement(g_ctx, boolLit, blockStmt, nullptr);

    g_impl->AstNodeSetParent(g_ctx, boolLit, ifStmt);
    g_impl->AstNodeSetParent(g_ctx, blockStmt, ifStmt);

    es2panda_AstNode *methodValue = g_impl->ClassElementValue(g_ctx, fooMethodDefinition);
    es2panda_AstNode *func = g_impl->FunctionExpressionFunction(g_ctx, methodValue);
    es2panda_AstNode *body = g_impl->ScriptFunctionBody(g_ctx, func);
    es2panda_AstNode **newStatements =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
    newStatements[0] = ifStmt;
    g_impl->BlockStatementSetStatements(g_ctx, body, newStatements, 1);
    g_impl->AstNodeSetParent(g_ctx, ifStmt, body);
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    FindMethod(ast);
    CreateThisToMethod();
    std::string createThisStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createThisStr.find("(this).x = 2;") == std::string::npos) {
        std::cout << "Fail to find create method value." << std::endl;
        return false;
    }

    UpdateThisToMethod();
    std::string updateThisStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateThisStr.find("(this).x = 5;") == std::string::npos) {
        std::cout << "Fail to find update method value." << std::endl;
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