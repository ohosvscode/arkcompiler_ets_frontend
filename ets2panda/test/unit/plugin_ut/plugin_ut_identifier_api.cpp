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
 *   AstNodeDumpJSONConst
 *   AstNodeIterateConst
 *   AstNodeParent
 *   AstNodeTransformChildrenRecursively
 *   ContextProgram
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier
 *   CreateIdentifier1
 *   CreateIdentifier2
 *   CreateLongType1
 *   CreateOpaqueTypeNode
 *   CreateVariableDeclarator1
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   IdentifierCloneReference
 *   IdentifierDecoratorsConst
 *   IdentifierIsAccessorConst
 *   IdentifierIsAnnotationDeclConst
 *   IdentifierIsAnnotationUsageConst
 *   IdentifierIsErrorPlaceHolderConst
 *   IdentifierIsIgnoreBoxConst
 *   IdentifierIsMutatorConst
 *   IdentifierIsOptionalConst
 *   IdentifierIsPrivateIdentConst
 *   IdentifierIsReceiverConst
 *   IdentifierIsReferenceConst
 *   IdentifierIsTdzConst
 *   IdentifierName
 *   IdentifierNameConst
 *   IdentifierSetAccessor
 *   IdentifierSetAnnotationDecl
 *   IdentifierSetAnnotationUsage
 *   IdentifierSetIgnoreBox
 *   IdentifierSetMutator
 *   IdentifierSetName
 *   IdentifierSetOptional
 *   IdentifierSetPrivate
 *   IdentifierSetTdz
 *   IdentifierValidateExpression
 *   IsFunctionDeclaration
 *   IsIdentifier
 *   IsVariableDeclaration
 *   IsVariableDeclarator
 *   NumberLiteralStrConst
 *   ProgramAst
 *   ScriptFunctionBody
 *   ScriptFunctionId
 *   UpdateIdentifier
 *   UpdateIdentifier1
 *   UpdateIdentifier2
 *   UpdateVariableDeclarator1
 *   VariableDeclarationDeclaratorsConst
 *   VariableDeclaratorFlag
 *   VariableDeclaratorId
 *   VariableDeclaratorInit
 */

static std::string g_source(R"(
    let name = 10;
    function main()
    {
         let a = 5;
    }
)");

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *g_letStatement = nullptr;
static es2panda_AstNode *g_nameLetStatement = nullptr;
static es2panda_AstNode *g_firstNameLetStatement = nullptr;
static es2panda_AstNode *g_addLetStatement = nullptr;
static es2panda_AstNode *g_minusLetStatement = nullptr;
static es2panda_AstNode *g_multiplyLetStatement = nullptr;
static es2panda_AstNode *g_mainScriptFunc = nullptr;
static es2panda_AstNode *g_defaultLetStatement = nullptr;
static es2panda_Context *g_ctx = nullptr;

static void FindLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLet);
        return;
    }
    g_letStatement = ast;
}

static void FindNameLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclarator(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindNameLet);
        return;
    }

    if (strcmp(g_impl->IdentifierName(g_ctx, g_impl->VariableDeclaratorId(g_ctx, ast)), "name") != 0) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindNameLet);
        return;
    }
    g_nameLetStatement = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMainDef);
        return;
    }
    auto scriptFunc = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    if (scriptFunc == nullptr ||
        std::string("main") != g_impl->IdentifierName(g_ctx, g_impl->ScriptFunctionId(g_ctx, scriptFunc))) {
        return;
    }
    g_mainScriptFunc = scriptFunc;
}

static void FindFirstNametIdentifier(es2panda_AstNode *ast)
{
    if (!g_impl->IsIdentifier(ast) || strcmp(g_impl->IdentifierName(g_ctx, ast), "firstName") != 0) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindFirstNametIdentifier);
        return;
    }

    g_firstNameLetStatement = ast;
}

static void FindDefaultLetStatement(es2panda_AstNode *ast)
{
    if (!g_impl->IsIdentifier(ast) || strcmp(g_impl->IdentifierName(g_ctx, ast), "*ERROR_LITERAL*") != 0) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindDefaultLetStatement);
        return;
    }

    g_defaultLetStatement = ast;
}

static void FindAddLetStatement(es2panda_AstNode *ast)
{
    if (!g_impl->IsIdentifier(ast) || strcmp(g_impl->IdentifierName(g_ctx, ast), "add") != 0) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindAddLetStatement);
        return;
    }

    g_addLetStatement = ast;
}

static void FindMinusLetStatement(es2panda_AstNode *ast)
{
    if (!g_impl->IsIdentifier(ast) || strcmp(g_impl->IdentifierName(g_ctx, ast), "minus") != 0) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMinusLetStatement);
        return;
    }

    g_minusLetStatement = ast;
}

static void FindMultiplyLetStatement(es2panda_AstNode *ast)
{
    if (!g_impl->IsIdentifier(ast) || strcmp(g_impl->IdentifierName(g_ctx, ast), "multiply") != 0) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMultiplyLetStatement);
        return;
    }

    g_multiplyLetStatement = ast;
}

/*
 *  Test node CAPI interface of identifier attributes
 */
static bool CheckEx(es2panda_Context *context, es2panda_AstNode *identNode)
{
    g_impl->IdentifierSetIgnoreBox(context, identNode);
    if (g_impl->IdentifierIsAnnotationDeclConst(context, identNode)) {
        std::cout << "The identNode is't annotation declaration." << std::endl;
        return false;
    }

    g_impl->IdentifierSetAnnotationDecl(context, identNode);
    if (!g_impl->IdentifierIsAnnotationDeclConst(context, identNode)) {
        std::cout << "The identNode should be annotation declaration." << std::endl;
        return false;
    }

    auto mainFuncDef = g_impl->ScriptFunctionBody(context, g_mainScriptFunc);
    if (g_impl->IdentifierIsOptionalConst(context, mainFuncDef)) {
        std::cout << "The optional of MainFuncDef should be false." << std::endl;
        return false;
    }

    g_impl->IdentifierSetOptional(context, mainFuncDef, true);
    if (!g_impl->IdentifierIsOptionalConst(context, mainFuncDef)) {
        std::cout << "The optional of MainFuncDef should be true." << std::endl;
        return false;
    }

    es2panda_AstNode *cloneNode =
        g_impl->IdentifierCloneReference(context, identNode, g_impl->AstNodeParent(context, identNode));
    if (cloneNode == nullptr) {
        std::cout << "The cloneNode is nullptr." << std::endl;
        return false;
    }

    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, cloneNode));
    if (res.find("private firstName") == std::string::npos) {
        std::cout << "Fail to clone identifier reference." << std::endl;
        return false;
    }

    size_t declaratorLen = 0;
    es2panda_AstNode **declarators =
        g_impl->VariableDeclarationDeclaratorsConst(context, g_letStatement, &declaratorLen);
    es2panda_AstNode *init = g_impl->VariableDeclaratorInit(context, declarators[0]);
    std::cout << g_impl->AstNodeDumpJSONConst(context, init) << std::endl;
    std::string res1(g_impl->NumberLiteralStrConst(context, init));
    if (res1.find("5") == std::string::npos) {
        std::cout << "Fail to get information via NumberLiteralStrConst." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test node CAPI interface of identifier attributes
 */
static bool Check(es2panda_Context *context, es2panda_AstNode *identNode)
{
    if (g_impl->IdentifierIsAnnotationUsageConst(context, identNode)) {
        std::cout << "The identNode shouldn't be annotation usage." << std::endl;
        return false;
    }

    g_impl->IdentifierSetAnnotationUsage(context, identNode);
    if (!g_impl->IdentifierIsAnnotationUsageConst(context, identNode)) {
        std::cout << "The identNode should be annotation usage." << std::endl;
        return false;
    }

    es2panda_ValidationInfo *validationInfoNode = g_impl->IdentifierValidateExpression(context, identNode);
    if (!validationInfoNode) {
        std::cout << "The validationInfoNode shouldn't be nullptr." << std::endl;
        return false;
    }

    if (g_impl->IdentifierIsAccessorConst(context, identNode)) {
        std::cout << "The identNode is't accessor by default." << std::endl;
        return false;
    }

    g_impl->IdentifierSetAccessor(context, identNode);
    if (g_impl->IdentifierIsMutatorConst(context, identNode)) {
        std::cout << "The identNode is't mutator by default." << std::endl;
        return false;
    }

    g_impl->IdentifierSetMutator(context, identNode);
    if (g_impl->IdentifierIsReceiverConst(context, identNode)) {
        std::cout << "The identNode is't receiver by default." << std::endl;
        return false;
    }

    if (g_impl->IdentifierIsReceiverConst(context, identNode)) {
        std::cout << "The identNode is't receiver by default." << std::endl;
        return false;
    }

    if (g_impl->IdentifierIsPrivateIdentConst(context, identNode)) {
        std::cout << "The identNode is private." << std::endl;
        return false;
    }

    g_impl->IdentifierSetPrivate(context, identNode, true);
    if (g_impl->IdentifierIsIgnoreBoxConst(context, identNode)) {
        std::cout << "The identNode is private." << std::endl;
        return false;
    }

    if (!CheckEx(context, identNode)) {
        return false;
    }

    return true;
}

/*
 *  Test node CAPI interface of identifier attributes
 *  "let name = 10;" is changed to "let firstName = 10;"
 */
static bool TestIdentifier(es2panda_Context *context)
{
    es2panda_AstNode *identNode = g_impl->VariableDeclaratorId(context, g_nameLetStatement);
    if (std::string(g_impl->IdentifierName(context, identNode)) != "name") {
        std::cout << "The identNode has wrong identifier." << std::endl;
        return false;
    }

    g_impl->IdentifierSetName(context, identNode, const_cast<char *>("firstName"));
    if (std::string(g_impl->IdentifierNameConst(context, identNode)) != "firstName") {
        std::cout << "Fail to set new identifier." << std::endl;
        return false;
    }
    if (g_impl->IdentifierIsTdzConst(context, identNode)) {
        std::cout << "The identifier flag of identNode should not be TDZ by default." << std::endl;
        return false;
    }

    g_impl->IdentifierSetTdz(context, identNode);
    if (!g_impl->IdentifierIsTdzConst(context, identNode)) {
        std::cout << "The identifier failed to set Tdz." << std::endl;
        return false;
    }

    if (g_impl->IdentifierIsReferenceConst(context, identNode)) {
        std::cout << "The reference attribute of identNode should be false." << std::endl;
        return false;
    }

    size_t n = 0;
    es2panda_AstNode **deciratirs = g_impl->IdentifierDecoratorsConst(context, identNode, &n);
    if (deciratirs == nullptr) {
        return false;
    }

    if (g_impl->IdentifierIsErrorPlaceHolderConst(context, identNode)) {
        std::cout << "The identifier flag of identNode shouldn't be ErrorPlaceHolder by default." << std::endl;
        return false;
    }

    if (!Check(context, identNode)) {
        return false;
    }

    return true;
}

es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName == "firstName") {
            // create
            es2panda_AstNode *newIdent = g_impl->CreateIdentifier(g_ctx);
            Es2pandaVariableDeclaratorFlag flag = g_impl->VariableDeclaratorFlag(g_ctx, ast);
            es2panda_AstNode *initNode = g_impl->VariableDeclaratorInit(g_ctx, ast);
            es2panda_AstNode *createNode = g_impl->CreateVariableDeclarator1(g_ctx, flag, newIdent, initNode);
            return createNode;
        } else if (identName == "*ERROR_LITERAL*") {
            // update
            es2panda_AstNode *newIdent = g_impl->UpdateIdentifier(g_ctx, id);
            Es2pandaVariableDeclaratorFlag flag = g_impl->VariableDeclaratorFlag(g_ctx, ast);
            es2panda_AstNode *initNode = g_impl->VariableDeclaratorInit(g_ctx, ast);
            es2panda_AstNode *updateNode = g_impl->UpdateVariableDeclarator1(g_ctx, ast, flag, newIdent, initNode);
            return updateNode;
        }
    }

    return ast;
}

/*
 *  Test creating  default identifiers
 *  "let firstName = 10;" is changed to "let *ERROR_LITERAL* = 10;" using the create interface
 */
static bool TestCreateDefaultIdentifier(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindFirstNametIdentifier);
    if (!g_firstNameLetStatement) {
        std::cout << "The ast hasn't default identifier." << std::endl;
        return false;
    }

    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, Transform, const_cast<char *>("transform"));

    std::string expectedStr("*ERROR_LITERAL*");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to create new identifier." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test updaing default identifiers
 *  "let *ERROR_LITERAL* = 10;" is changed to "let *ERROR_LITERAL* = 10;" using the update interface
 */
static bool TestUpdateIdentifierDefault(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindDefaultLetStatement);
    if (!g_defaultLetStatement) {
        std::cout << "The ast hasn't default let statement." << std::endl;
        return false;
    }

    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, Transform, const_cast<char *>("transform"));

    std::string expectedStr("*ERROR_LITERAL*");
    std::string letStatement(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (letStatement.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to update identifier." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *Transform2(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName == "*ERROR_LITERAL*") {
            // create
            es2panda_AstNode *newIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("add"));
            Es2pandaVariableDeclaratorFlag flag = g_impl->VariableDeclaratorFlag(g_ctx, ast);
            es2panda_AstNode *initNode = g_impl->VariableDeclaratorInit(g_ctx, ast);
            es2panda_AstNode *createNode = g_impl->CreateVariableDeclarator1(g_ctx, flag, newIdent, initNode);
            return createNode;
        } else if (identName == "add") {
            // update
            es2panda_AstNode *newIdent = g_impl->UpdateIdentifier1(g_ctx, id, const_cast<char *>("minus"));
            Es2pandaVariableDeclaratorFlag flag = g_impl->VariableDeclaratorFlag(g_ctx, ast);
            es2panda_AstNode *initNode = g_impl->VariableDeclaratorInit(g_ctx, ast);
            es2panda_AstNode *updateNode = g_impl->UpdateVariableDeclarator1(g_ctx, ast, flag, newIdent, initNode);
            return updateNode;
        }
    }

    return ast;
}

/*
 *  Test creating  named identifiers
 *  "let *ERROR_LITERAL* = 10;" is changed to "let add = 10;" using the create interface
 */
static bool TestCreateNamedIdentifier(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindDefaultLetStatement);
    if (!g_defaultLetStatement) {
        std::cout << "The ast hasn't default let statement." << std::endl;
        return false;
    }

    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, Transform2, const_cast<char *>("transform2"));

    std::string expectedStr("add");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to create new add identifier." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test  updating named identifiers
 *  "let *ERROR_LITERAL* = 10;" is changed to "let add = 10;" using the update interface
 */
static bool TestUpdateNamedIdentifier(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindAddLetStatement);
    if (!g_addLetStatement) {
        std::cout << "The ast hasn't add let statement." << std::endl;
        return false;
    }

    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, Transform2, const_cast<char *>("transform2"));

    std::string expectedStr("minus");
    std::string letStatement(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (letStatement.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to update named identifier." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *Transform3(es2panda_AstNode *ast)
{
    if (g_impl->IsVariableDeclarator(ast)) {
        es2panda_AstNode *id = g_impl->VariableDeclaratorId(g_ctx, ast);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName == "minus") {
            // create
            es2panda_AstNode *typeNode = g_impl->CreateOpaqueTypeNode(g_ctx, g_impl->CreateLongType1(g_ctx, 10));
            es2panda_AstNode *newIdent = g_impl->CreateIdentifier2(g_ctx, const_cast<char *>("multiply"), typeNode);
            Es2pandaVariableDeclaratorFlag flag = g_impl->VariableDeclaratorFlag(g_ctx, ast);
            es2panda_AstNode *initNode = g_impl->VariableDeclaratorInit(g_ctx, ast);
            es2panda_AstNode *createNode = g_impl->CreateVariableDeclarator1(g_ctx, flag, newIdent, initNode);
            return createNode;
        } else if (identName == "multiply") {
            // update
            es2panda_AstNode *typeNode = g_impl->CreateOpaqueTypeNode(g_ctx, g_impl->CreateLongType1(g_ctx, 20));
            es2panda_AstNode *newIdent = g_impl->UpdateIdentifier2(g_ctx, id, const_cast<char *>("sum"), typeNode);
            Es2pandaVariableDeclaratorFlag flag = g_impl->VariableDeclaratorFlag(g_ctx, ast);
            es2panda_AstNode *initNode = g_impl->VariableDeclaratorInit(g_ctx, ast);
            es2panda_AstNode *updateNode = g_impl->UpdateVariableDeclarator1(g_ctx, ast, flag, newIdent, initNode);
            return updateNode;
        }
    }

    return ast;
}

/*
 *  Test creating named identifiers with typeAnnotation
 *  "let minus = 10;" is changed to "let multiply = 10;" using the create interface
 */
static bool TestCreateNamedIdentifierWithTypeAnnotation(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindMinusLetStatement);
    if (!g_minusLetStatement) {
        std::cout << "The ast hasn't minus let statement." << std::endl;
        return false;
    }

    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, Transform3, const_cast<char *>("transform3"));

    std::string expectedStr("multiply");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to create new multiply identifier." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test updating named identifiers with typeAnnotation
 *  "let multiply = 10;" is changed to "let sum = 10;" using the update interface
 */
static bool TestUpdateNamedIdentifierWithTypeAnnotation(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindMultiplyLetStatement);
    if (!g_multiplyLetStatement) {
        std::cout << "The ast hasn't multiply let statement." << std::endl;
        return false;
    }

    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, Transform3, const_cast<char *>("transform3"));

    std::string expectedStr("sum");
    std::string letStatement(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (letStatement.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to update multiply identifier." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Various testing entrances
 */
static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindLet);
    g_impl->AstNodeIterateConst(context, ast, FindNameLet);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    std::cout << g_impl->AstNodeDumpJSONConst(context, ast) << std::endl;
    if (!g_mainScriptFunc || !g_letStatement || !g_nameLetStatement) {
        return false;
    }

    if (!TestIdentifier(context)) {
        return false;
    }

    if (!TestCreateDefaultIdentifier(context, ast)) {
        return false;
    }

    if (!TestUpdateIdentifierDefault(context, ast)) {
        return false;
    }

    if (!TestCreateNamedIdentifier(context, ast)) {
        return false;
    }

    if (!TestUpdateNamedIdentifier(context, ast)) {
        return false;
    }

    if (!TestCreateNamedIdentifierWithTypeAnnotation(context, ast)) {
        return false;
    }

    if (!TestUpdateNamedIdentifierWithTypeAnnotation(context, ast)) {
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
