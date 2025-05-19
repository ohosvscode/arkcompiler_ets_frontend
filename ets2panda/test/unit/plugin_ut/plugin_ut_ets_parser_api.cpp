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
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or g_g_implied.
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
 * AllocMemory
 * AstNodeDumpEtsSrcConst
 * AstNodeSetParent
 * ContextProgram
 * CreateConfig
 * CreateContextFromString
 * CreateExpressionStatement
 * CreateIdentifier1
 * DestroyConfig
 * ETSParserCreateExpression
 * ETSParserCreateFormattedClassDeclaration
 * ETSParserCreateFormattedClassFieldDefinition
 * ETSParserCreateFormattedExpression
 * ETSParserCreateFormattedExpression1
 * ETSParserCreateFormattedStatement
 * ETSParserCreateFormattedStatements
 * ETSParserCreateFormattedTopLevelStatement
 * ETSParserCreateStatements
 * ETSParserFormattingFileName
 * ProgramAst
 */

static es2panda_Impl *g_impl = nullptr;

static std::string source = R"(
(x: number) => x * 2

class Utils { static version = 1.0; }

)";

static es2panda_Context *g_ctx = nullptr;

es2panda_AstNode *parNode;
es2panda_Context *newCtx;

static es2panda_AstNode *CreateExpressionHandle()
{
    es2panda_AstNode *expr =
        g_impl->ETSParserCreateExpression(g_ctx, const_cast<char *>("(a: number) => a * 5"),
                                          Es2pandaExpressionParseFlags::EXPRESSION_PARSE_FLAGS_NO_OPTS);
    es2panda_AstNode *exprStatement = g_impl->CreateExpressionStatement(g_ctx, expr);
    g_impl->AstNodeSetParent(g_ctx, expr, exprStatement);
    return exprStatement;
}

static es2panda_AstNode *CreateFormattedExpressionHandle()
{
    es2panda_AstNode *formattedExpr =
        g_impl->ETSParserCreateFormattedExpression(g_ctx, const_cast<char *>("(a: number) => a *10"), nullptr, 0);
    es2panda_AstNode *formattedExprStatement = g_impl->CreateExpressionStatement(g_ctx, formattedExpr);
    g_impl->AstNodeSetParent(g_ctx, formattedExpr, formattedExprStatement);
    return formattedExprStatement;
}

static es2panda_AstNode *CreateFormattedExpression1Handle()
{
    es2panda_AstNode *formattedExpr =
        g_impl->ETSParserCreateFormattedExpression1(g_ctx, const_cast<char *>("(a: number) => a * 15"), nullptr, 0);
    es2panda_AstNode *formattedExprStatement = g_impl->CreateExpressionStatement(g_ctx, formattedExpr);
    g_impl->AstNodeSetParent(g_ctx, formattedExpr, formattedExprStatement);
    return formattedExprStatement;
}

static es2panda_AstNode *ETSParserCreateStatementsHandle()
{
    size_t returnTypeLen = 0;
    es2panda_AstNode **states =
        g_impl->ETSParserCreateStatements(g_ctx, const_cast<char *>("(b: number) => b * 5"), &returnTypeLen);
    return states[0];
}

static es2panda_AstNode *ETSParserCreateFormattedStatementHandle()
{
    size_t insertingNodesLen = 0;
    es2panda_AstNode *states = g_impl->ETSParserCreateFormattedStatement(
        g_ctx, const_cast<char *>("(b: number) => b * 10"), nullptr, insertingNodesLen);
    return states;
}

static es2panda_AstNode *ETSParserCreateFormattedStatementsHandle()
{
    size_t returnTypeLen = 0;
    size_t insertingNodesLen = 0;
    es2panda_AstNode **states = g_impl->ETSParserCreateFormattedStatements(
        g_ctx, const_cast<char *>("(b: number) => b * 15"), nullptr, insertingNodesLen, &returnTypeLen);
    return states[0];
}

static es2panda_AstNode *ETSParserCreateFormattedClassDeclarationHandle()
{
    es2panda_AstNode *formattedClass = g_impl->ETSParserCreateFormattedClassDeclaration(
        g_ctx, const_cast<char *>("class newUtils { static version = 2.0; }"), nullptr, 0, false);
    return formattedClass;
}

static es2panda_AstNode *ETSParserCreateFormattedClassFieldDefinitionHandle()
{
    es2panda_AstNode *expr =
        g_impl->ETSParserCreateExpression(g_ctx, const_cast<char *>("(x: number) => x * 2"),
                                          Es2pandaExpressionParseFlags::EXPRESSION_PARSE_FLAGS_NO_OPTS);
    es2panda_AstNode *exprStatement = g_impl->CreateExpressionStatement(g_ctx, expr);
    g_impl->AstNodeSetParent(g_ctx, expr, exprStatement);
    es2panda_AstNode **properties =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
    properties[0] = exprStatement;
    es2panda_AstNode *field =
        g_impl->ETSParserCreateFormattedClassFieldDefinition(g_ctx, const_cast<char *>("field: number"), properties, 1);
    g_impl->AstNodeSetParent(g_ctx, exprStatement, field);
    return field;
}

static es2panda_AstNode *ETSParserCreateFormattedTopLevelStatementHandle()
{
    es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("debounce"));
    es2panda_AstNode *insertions[] = {ident};
    es2panda_AstNode *topLevel = g_impl->ETSParserCreateFormattedTopLevelStatement(
        g_ctx, const_cast<char *>("const debounce = (x: number) => x"), insertions, 1);
    g_impl->AstNodeSetParent(g_ctx, ident, topLevel);
    return topLevel;
}

static bool Handle1(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *programNode = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    es2panda_AstNode *createState = ETSParserCreateStatementsHandle();
    PrependStatementToProgram(context, programNode, createState);
    std::string createStateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStateStr.find("(b: number) => ((b) * (5))") == std::string::npos) {
        std::cout << "Fail to find create statements value." << std::endl;
        return false;
    }

    es2panda_AstNode *createformattedState = ETSParserCreateFormattedStatementHandle();
    PrependStatementToProgram(context, programNode, createformattedState);
    std::string createformattedStateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createformattedStateStr.find("(b: number) => ((b) * (10))") == std::string::npos) {
        std::cout << "Fail to find create formatted statements value." << std::endl;
        return false;
    }

    es2panda_AstNode *createformattedStates = ETSParserCreateFormattedStatementsHandle();
    PrependStatementToProgram(context, programNode, createformattedStates);
    std::string createformattedStatesStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createformattedStatesStr.find("(b: number) => ((b) * (15))") == std::string::npos) {
        std::cout << "Fail to find create formatted statements1 value." << std::endl;
        return false;
    }

    es2panda_AstNode *createClass = ETSParserCreateFormattedClassDeclarationHandle();
    PrependStatementToProgram(context, programNode, createClass);
    std::string createClassStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createClassStr.find("public static version = 2.0;") == std::string::npos) {
        std::cout << "Fail to find create class value." << std::endl;
        return false;
    }

    es2panda_AstNode *createClassField = ETSParserCreateFormattedClassFieldDefinitionHandle();
    PrependStatementToProgram(context, programNode, createClassField);
    std::string createClassFieldStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createClassFieldStr.find("field: number") == std::string::npos) {
        std::cout << "Fail to find create class fieldDefinition value." << std::endl;
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *programNode = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    es2panda_AstNode *createExpression = CreateExpressionHandle();
    PrependStatementToProgram(context, programNode, createExpression);

    std::string createExpr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createExpr.find("((a: number) => ((a) * (5)))") == std::string::npos) {
        std::cout << "Fail to find create expression value." << std::endl;
        return false;
    }

    es2panda_AstNode *createFormatExpr = CreateFormattedExpressionHandle();
    PrependStatementToProgram(context, programNode, createFormatExpr);
    std::string createforExpr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createforExpr.find("((a: number) => ((a) * (10)))") == std::string::npos) {
        std::cout << "Fail to find create formatted expression value." << std::endl;
        return false;
    }

    es2panda_AstNode *createFormatExpr1 = CreateFormattedExpression1Handle();
    PrependStatementToProgram(context, programNode, createFormatExpr1);
    std::string createforExpr1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createforExpr1.find("((a: number) => ((a) * (15)))") == std::string::npos) {
        std::cout << "Fail to find create formatted expression1 value." << std::endl;
        return false;
    }

    es2panda_AstNode *createFormatTop = ETSParserCreateFormattedTopLevelStatementHandle();
    PrependStatementToProgram(context, programNode, createFormatTop);
    std::string createFormatTopStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createFormatTopStr.find("const debounce = ((x: number) => x)") == std::string::npos) {
        std::cout << "Fail to find create formatted top level statement value." << std::endl;
        return false;
    }

    char *srcFile = g_impl->ETSParserFormattingFileName(context);
    if (srcFile == nullptr) {
        std::cout << "Fail to get source file name." << std::endl;
        return false;
    }

    if (!Handle1(context, ast)) {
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
