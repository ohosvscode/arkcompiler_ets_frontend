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
 *   AstNodeTransformChildrenRecursively
 *   BigIntLiteralStrConst
 *   BooleanLiteralValueConst
 *   CharLiteralCharConst
 *   ContextProgram
 *   CreateBigIntLiteral
 *   CreateBooleanLiteral
 *   CreateCharLiteral
 *   CreateCharLiteral1
 *   CreateConfig
 *   CreateContextFromString
 *   CreateNullLiteral
 *   CreateStringLiteral
 *   CreateStringLiteral1
 *   CreateUndefinedLiteral
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   IdentifierName
 *   IsBigIntLiteral
 *   IsBooleanLiteral
 *   IsCharLiteral
 *   IsFunctionDeclaration
 *   IsNullLiteral
 *   IsNumberLiteral
 *   IsStringLiteral
 *   IsVariableDeclaration
 *   IsVariableDeclarator
 *   ProgramAst
 *   ScriptFunctionId
 *   StringLiteralStrConst
 *   UpdateBigIntLiteral
 *   UpdateBooleanLiteral
 *   UpdateCharLiteral
 *   UpdateCharLiteral1
 *   UpdateNullLiteral
 *   UpdateStringLiteral
 *   UpdateStringLiteral1
 *   UpdateUndefinedLiteral
 *   UpdateVariableDeclarator1
 *   VariableDeclaratorId
 */

static std::string g_source(R"(
function main()
{
    let a = 5;
}
)");
static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *g_letStatement = nullptr;
static es2panda_AstNode *g_mainScriptFunc = nullptr;
static es2panda_AstNode *g_bigIntLiteral = nullptr;
static es2panda_AstNode *g_boolLiteral = nullptr;
static es2panda_AstNode *g_nullLiteral = nullptr;
static es2panda_AstNode *g_charLiteral = nullptr;
static es2panda_AstNode *g_numberLiteral = nullptr;
static es2panda_AstNode *g_stringLiteral = nullptr;
static es2panda_AstNode *g_undefinedLiteral = nullptr;
static es2panda_Context *g_ctx = nullptr;
static std::string g_mainFuncName = "main";

static void FindLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLet);
        return;
    }
    g_letStatement = ast;
}

static void FindNumberLiteral(es2panda_AstNode *ast)
{
    if (!g_impl->IsNumberLiteral(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindNumberLiteral);
        return;
    }
    g_numberLiteral = ast;
}

static void FindBigIntLiteral(es2panda_AstNode *ast)
{
    if (!g_impl->IsBigIntLiteral(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindBigIntLiteral);
        return;
    }
    g_bigIntLiteral = ast;
}

static void FindBoolLiteral(es2panda_AstNode *ast)
{
    if (!g_impl->IsBooleanLiteral(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindBoolLiteral);
        return;
    }
    g_boolLiteral = ast;
}

static void FindNullLiteral(es2panda_AstNode *ast)
{
    if (!g_impl->IsNullLiteral(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindNullLiteral);
        return;
    }
    g_nullLiteral = ast;
}

static void FindCharLiteral(es2panda_AstNode *ast)
{
    if (!g_impl->IsCharLiteral(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindCharLiteral);
        return;
    }
    g_charLiteral = ast;
}

static void FindStringLiteral(es2panda_AstNode *ast)
{
    if (!g_impl->IsStringLiteral(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindStringLiteral);
        return;
    }
    g_stringLiteral = ast;
}

static void FindUndefinedLiteral(es2panda_AstNode *ast)
{
    if (!g_impl->IsUndefinedLiteral(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindUndefinedLiteral);
        return;
    }
    g_undefinedLiteral = ast;
}

static void FindMainFuncDecl(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMainFuncDecl);
        return;
    }
    auto scriptFunc = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    if (!scriptFunc ||
        std::string(g_mainFuncName) != g_impl->IdentifierName(g_ctx, g_impl->ScriptFunctionId(g_ctx, scriptFunc))) {
        return;
    }
    g_mainScriptFunc = scriptFunc;
}

static bool CheckNumberLiteral(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindNumberLiteral);
    if (!g_numberLiteral) {
        std::cerr << "The g_numberLiteral is nullptr." << std::endl;
        return false;
    }

    if (!g_impl->IsNumberLiteral(g_numberLiteral)) {
        std::cerr << "The g_numberLiteral is not a number." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateBigIntLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *literalNode = g_impl->CreateBigIntLiteral(g_ctx, const_cast<char *>("98786"));
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, literalNode);
        return newDeclarator;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateBigIntLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *literalNode =
            g_impl->UpdateBigIntLiteral(g_ctx, g_bigIntLiteral, const_cast<char *>("123456897"));
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, literalNode);
        return newDeclarator;
    }

    return ast;
}

/*
 *   Test creating and updating big int literals
 *   1. "let a = 5" is changed to "let a = 98786n" by CreateBigIntLiteral.
 *   2. "let a = 98786n" is changed to "let a = 123456897n" by UpdateBigIntLiteral.
 */
static bool TestBigIntLiteral(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateBigIntLiteral,
                                                const_cast<char *>("transformcreatebigintliteral"));

    std::string expectedStr("let a = 98786n");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with CreateBigIntLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindBigIntLiteral);
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateBigIntLiteral,
                                                const_cast<char *>("transformupdatebigintliteral"));

    std::string expectedStr1("let a = 123456897n");
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res1.find(expectedStr1) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with UpdateBigIntLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindBigIntLiteral);
    if (!g_bigIntLiteral) {
        std::cerr << "The g_bigIntLiteral is nullptr." << std::endl;
        return false;
    }

    auto literal = g_impl->BigIntLiteralStrConst(context, g_bigIntLiteral);
    if (literal == nullptr) {
        std::cerr << "BigIntLiteralStrConst returns literal with nullptr." << std::endl;
        return false;
    }

    if (std::string(literal) != "123456897") {
        std::cerr << "Fail to perform BigIntLiteralStrConst." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateBooleanLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }
        es2panda_AstNode *boolNode = g_impl->CreateBooleanLiteral(g_ctx, true);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, boolNode);
        return newDeclarator;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateBooleanLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *boolNode = g_impl->UpdateBooleanLiteral(g_ctx, g_boolLiteral, false);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, boolNode);
        return newDeclarator;
    }

    return ast;
}

/*
 *   Test the creation and updating of Boolean literals
 *   1. "let a = 123456897n" is change to "let a = true" by CreateBooleanLiteral
 *   2. "let a = true" is change to "let a = false" by UpdateBooleanLiteral
 */
static bool TestBooleanLiteral(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateBooleanLiteral,
                                                const_cast<char *>("transformcreatebooleanliteral"));

    std::string expectedStr("let a = true");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with CreateBooleanLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindBoolLiteral);
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateBooleanLiteral,
                                                const_cast<char *>("transformupdatebooleanliteral"));

    std::string expectedStr1("let a = false");
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res1.find(expectedStr1) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with UpdateBooleanLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindBoolLiteral);
    if (!g_boolLiteral) {
        std::cerr << "The g_boolLiteral is nullptr." << std::endl;
        return false;
    }

    if (g_impl->BooleanLiteralValueConst(context, g_boolLiteral)) {
        std::cerr << "BooleanLiteralValueConst returns wrong value." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateNullLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }
        es2panda_AstNode *nullLiteralNode = g_impl->CreateNullLiteral(g_ctx);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, nullLiteralNode);

        return newDeclarator;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateNullLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *nullLiteralNode = g_impl->UpdateNullLiteral(g_ctx, g_nullLiteral);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, nullLiteralNode);

        return newDeclarator;
    }

    return ast;
}

/*
 *   Test creating and updating null literals
 *   1. "let a = false" is change to "let a = null" by CreateNullLiteral
 *   2. "let a = null" is change to "let a = null" by UpdateNullLiteral
 */
static bool TestNullLiteral(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateNullLiteral,
                                                const_cast<char *>("transformcreatenullliteral"));

    std::string expectedStr("let a = null");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with CreateNullLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindNullLiteral);
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateNullLiteral,
                                                const_cast<char *>("transformupdatenullliteral"));

    std::string expectedStr1("let a = null");
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res1.find(expectedStr1) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with UpdateNullLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindNullLiteral);
    if (!g_nullLiteral) {
        std::cerr << "The g_nullLiteral is nullptr." << std::endl;
        return false;
    }
    if (!g_impl->IsNullLiteral(g_nullLiteral)) {
        std::cerr << "The g_nullLiteral is't  NullLiteral type." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateCharLiteral1(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }
        const char16_t u16char = u'A';
        es2panda_AstNode *charNode = g_impl->CreateCharLiteral1(g_ctx, u16char);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, charNode);

        return newDeclarator;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateCharLiteral1(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        char16_t newU16char = u'B';
        es2panda_AstNode *charNode = g_impl->UpdateCharLiteral1(g_ctx, g_charLiteral, newU16char);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, charNode);

        return newDeclarator;
    }

    return ast;
}

/*
 *   Test the creation and updating of character literals
 *   1. "let a = null" is change to "let a = c'A'" by CreateCharLiteral
 *   2. "let a = c'A'" is change to "let a = c'B'" by UpdateCharLiteral
 */
static bool TestCharLiteral(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateCharLiteral1,
                                                const_cast<char *>("transformcreatecharliteral1"));

    std::string expectedStr("let a = c'A'");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with CreateCharLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindCharLiteral);
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateCharLiteral1,
                                                const_cast<char *>("transformupdatecharliteral1"));

    std::string expectedStr1("let a = c'B'");
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res1.find(expectedStr1) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with UpdateCharLiteral." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateCharLiteralDefault(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *charNode = g_impl->CreateCharLiteral(g_ctx);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, charNode);

        return newDeclarator;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateCharLiteralDefault(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *charNode = g_impl->UpdateCharLiteral(g_ctx, g_charLiteral);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, charNode);

        return newDeclarator;
    }

    return ast;
}

/*
 *   Test the creation and updating of character literals
 *   1. "let a = c'B'" is change to "let a = 0" by CreateCharLiteral
 *   2. "let a = 0" is change to "let a = 0" by UpdateCharLiteral
 */
static bool TestCharLiteralDefault(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateCharLiteralDefault,
                                                const_cast<char *>("transformcreatecharliteraldefault"));

    std::string expectedStr("let a = 0");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with CreateCharLiteral1." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindCharLiteral);
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateCharLiteralDefault,
                                                const_cast<char *>("transformupdatecharliteraldefault"));

    std::string expectedStr1("let a = 0");
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res1.find(expectedStr1) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with UpdateCharLiteral1." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindCharLiteral);
    if (!g_charLiteral) {
        std::cerr << "The g_charLiteral is nullptr." << std::endl;
        return false;
    }

    if (!g_impl->IsCharLiteral(g_charLiteral)) {
        std::cerr << "The g_charLiteral is't  CharLiteral type." << std::endl;
        return false;
    }

    char16_t varChar16 = g_impl->CharLiteralCharConst(context, g_charLiteral);
    if (varChar16 != 0) {
        std::cerr << "Fail to perform CharLiteralCharConst." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateStringLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *stringNode = g_impl->CreateStringLiteral(g_ctx);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, stringNode);

        return newDeclarator;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateStringLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *stringNode = g_impl->UpdateStringLiteral(g_ctx, g_stringLiteral);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, stringNode);

        return newDeclarator;
    }

    return ast;
}

/*
 *   Test creating and updating empty string literals. And getting string literals.
 *   1. "let a = 0" is change to "let a = """ by CreateStringLiteral
 *   2. "let a = """ is change to "let a = """ by UpdateStringLiteral
 */
static bool TestStringLiteral(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateStringLiteral,
                                                const_cast<char *>("transformcreatestringliteral"));

    std::string expectedStr("let a = \"\"");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with CreateStringLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindStringLiteral);
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateStringLiteral,
                                                const_cast<char *>("transformupdatestringliteral"));

    std::string expectedStr1("let a = \"\"");
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res1.find(expectedStr1) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with UpdateStringLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindStringLiteral);
    if (!g_stringLiteral) {
        std::cerr << "The g_stringLiteral is nullprt." << std::endl;
        return false;
    }

    if (!g_impl->IsStringLiteral(g_stringLiteral)) {
        std::cerr << "The g_stringLiteral is not StringLiteral." << std::endl;
        return false;
    }

    auto stringLiteral = g_impl->StringLiteralStrConst(context, g_stringLiteral);
    if (stringLiteral == nullptr) {
        std::cerr << "The stringLiteral is nullptr." << std::endl;
        return false;
    }
    if (strcmp(stringLiteral, "") != 0) {
        std::cerr << "Fail to perform StringLiteralStrConst." << std::endl;
        return false;
    }

    es2panda_AstNode *stringNode2 = g_impl->CreateStringLiteral1(context, const_cast<char *>("test"));
    if (!stringNode2) {
        std::cerr << "The stringNode2 is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *updateNode2 = g_impl->UpdateStringLiteral1(context, stringNode2, const_cast<char *>("foo"));
    if (!updateNode2) {
        std::cerr << "The updateNode2 is nullptr." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateStringLiteral1(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *stringNode = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("foo"));
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, stringNode);

        return newDeclarator;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateStringLiteral1(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *stringNode = g_impl->UpdateStringLiteral1(g_ctx, g_stringLiteral, const_cast<char *>("test"));
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, stringNode);

        return newDeclarator;
    }

    return ast;
}

/*
 *   Test creating and updating empty string literals. And getting string literals.
 *   1. "let a = """ is change to "let a = "foo"" by CreateStringLiteral1
 *   2. "let a = "foo"" is change to "let a = "test"" by UpdateStringLiteral1
 */
static bool TestStringLiteral1(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateStringLiteral1,
                                                const_cast<char *>("transformcreatestringliteral1"));

    std::string expectedStr("let a = \"foo\"");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with CreateStringLiteral1." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindStringLiteral);
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateStringLiteral1,
                                                const_cast<char *>("transformupdatestringliteral1"));

    std::string expectedStr1("let a = \"test\"");
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res1.find(expectedStr1) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with UpdateStringLiteral1." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *TransformCreateUndefinedLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *undefNode = g_impl->CreateUndefinedLiteral(g_ctx);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, undefNode);

        return newDeclarator;
    }

    return ast;
}

es2panda_AstNode *TransformUpdateUndefinedLiteral(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName != "a") {
            return ast;
        }

        es2panda_AstNode *undefNode = g_impl->UpdateUndefinedLiteral(g_ctx, g_undefinedLiteral);
        es2panda_AstNode *newDeclarator = g_impl->UpdateVariableDeclarator1(
            g_ctx, ast, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, id, undefNode);

        return newDeclarator;
    }

    return ast;
}

/*
 *   Test the creation of undefined literals
 *   1. "let a = "test"" is change to "let a = undefined" by CreateUndefinedLiteral
 *   2. "let a = undefined" is change to "let a = undefined" by UpdateUndefinedLiteral
 */
static bool TestUndefinedLiteral(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformCreateUndefinedLiteral,
                                                const_cast<char *>("transformcreateundefinedliteral"));

    std::string expectedStr("let a = undefined");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with CreateUndefinedLiteral." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(g_ctx, ast, FindUndefinedLiteral);
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateUndefinedLiteral,
                                                const_cast<char *>("transformupdateundefinedliteral"));

    std::string expectedStr1("let a = undefined");
    std::string res1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res1.find(expectedStr1) == std::string::npos) {
        std::cerr << "Fail to update let statement in main function with UpdateUndefinedLiteral." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Various testing entrances
 */
static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_ctx = context;
    g_impl->AstNodeIterateConst(context, ast, FindLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainFuncDecl);
    if (!g_letStatement || !g_mainScriptFunc) {
        return false;
    }
    if (!CheckNumberLiteral(context, ast)) {
        return false;
    }

    if (!TestBigIntLiteral(context, ast)) {
        return false;
    }

    if (!TestBooleanLiteral(context, ast)) {
        return false;
    }

    if (!TestNullLiteral(context, ast)) {
        return false;
    }

    if (!TestCharLiteral(context, ast)) {
        return false;
    }

    if (!TestCharLiteralDefault(context, ast)) {
        return false;
    }

    if (!TestStringLiteral(context, ast)) {
        return false;
    }

    if (!TestStringLiteral1(context, ast)) {
        return false;
    }

    if (!TestUndefinedLiteral(context, ast)) {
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
    if (!g_ctx) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, Handle);
    if (retCode != 0) {
        std::cerr << "Fail to execute on AfterParse phase" << std::endl;
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
