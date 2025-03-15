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
 *   es2panda_AstNode *(*CreateETSNullTypeIr)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateETSNullTypeIr)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateETSUndefinedTypeIr)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateETSUndefinedTypeIr)(es2panda_Context *context, es2panda_AstNode *original);
 *   bool (*IsBigIntLiteral)(es2panda_AstNode *ast);
 *   bool (*IsBooleanLiteral)(es2panda_AstNode *ast);
 *   bool (*IsCharLiteral)(es2panda_AstNode *ast);
 *   bool (*IsNullLiteral)(es2panda_AstNode *ast);
 *   bool (*IsStringLiteral)(es2panda_AstNode *ast);
 *   es2panda_AstNode *(*CreateNullLiteral)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateNullLiteral)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateStringLiteral)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateStringLiteral)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*UpdateStringLiteral1)(es2panda_Context *context, es2panda_AstNode *original, char *str);
 *   const char *(*StringLiteralStrConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateUndefinedLiteral)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateUndefinedLiteral)(es2panda_Context *context, es2panda_AstNode *original);
 *   char const *(*AstNodeName)(es2panda_AstNode *ast);
 *   const char *(*IdentifierNameConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateFunctionExpression)(es2panda_Context *context, es2panda_AstNode *func);
 *   es2panda_AstNode *(*UpdateFunctionExpression)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                 es2panda_AstNode *func);
 *   es2panda_AstNode *(*CreateFunctionExpression1)(es2panda_Context *context, es2panda_AstNode *namedExpr,
 *                                                  es2panda_AstNode *func);
 *   es2panda_AstNode *(*UpdateFunctionExpression1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                  es2panda_AstNode *namedExpr, es2panda_AstNode *func);
 *   const es2panda_AstNode *(*FunctionExpressionFunctionConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*FunctionExpressionFunction)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   &bool (*FunctionExpressionIsAnonymousConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*FunctionExpressionId)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*IsVariableDeclaration)(es2panda_AstNode *ast);
 *   void (*AstNodeIterateConst)(es2panda_Context *context, es2panda_AstNode *classInstance, NodeTraverser cb);
 *   bool (*IsMethodDefinition)(es2panda_AstNode *ast);
 *   es2panda_AstNode *(*MethodDefinitionFunction)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   char *(*IdentifierName)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ScriptFunctionId)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*AstNodeSetParent)(es2panda_Context *context, es2panda_AstNode *classInstance, es2panda_AstNode *parent);
 *   char *(*AstNodeDumpJSONConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateIdentifier1)(es2panda_Context *context, char *name);
 *   void *(*AllocMemory)(es2panda_Context *context, size_t numberOfElements, size_t sizeOfElement);
 *   es2panda_AstNode *(*ProgramAst)(es2panda_Program *program);
 *   es2panda_Program *(*ContextProgram)(es2panda_Context *context);
 *   es2panda_Config *(*CreateConfig)(int argc, char const *const *argv);
 *   es2panda_Context *(*CreateContextFromString)(es2panda_Config *config, const char *source, char const *file_name);
 *   es2panda_Context *(*ProceedToState)(es2panda_Context *context, es2panda_ContextState state);
 *   es2panda_ContextState (*ContextState)(es2panda_Context *context);
 *   es2panda_AstNode *(*CreateNumberLiteral)(es2panda_Context *ctx, int32_t value);
 *   void (*DestroyConfig)(es2panda_Config *config);
 *
 */
static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { \nlet a = 5;\n }");
static es2panda_AstNode *letStatement = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;
static std::string customFuncName = "foo";
static std::string mainFuncName = "main";

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindLet(es2panda_AstNode *ast)
{
    if (!impl->IsVariableDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindLet);
        return;
    }
    letStatement = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!impl->IsMethodDefinition(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    auto scriptFunc = impl->MethodDefinitionFunction(ctx, ast);
    if (scriptFunc == nullptr ||
        std::string(mainFuncName) != impl->IdentifierName(ctx, impl->ScriptFunctionId(ctx, scriptFunc))) {
        return;
    }
    mainScriptFunc = scriptFunc;
}

static bool CheckFuntionDefinition(es2panda_Context *context, es2panda_AstNode *methodDef)
{
    char const *name = impl->AstNodeName(methodDef);
    if (name == nullptr) {
        std::cout << "The methodDef has abnormal name." << std::endl;
        return false;
    }

    const std::string identName = std::string(impl->IdentifierNameConst(
        context, impl->ScriptFunctionId(ctx, impl->MethodDefinitionFunction(ctx, methodDef))));
    if (identName != mainFuncName) {
        std::cout << "The methodDef has wrong identifier name: " << identName << std::endl;
        return false;
    }

    if (impl->AstNodeIsConstructorConst(context, methodDef)) {
        std::cout << "The methodDef should't be constructor, please check it." << std::endl;
        return false;
    }

    if (impl->AstNodeIsAbstractConst(context, methodDef)) {
        std::cout << "The methodDef should't be abstract, please check it." << std::endl;
        return false;
    }

    if (!impl->AstNodeIsPublicConst(context, methodDef)) {
        std::cout << "The methodDef should be public, please check it." << std::endl;
        return false;
    }

    if (impl->AstNodeIsProtectedConst(context, methodDef)) {
        std::cout << "The methodDef is protected, please check it." << std::endl;
        return false;
    }

    if (impl->AstNodeIsPrivateConst(context, methodDef)) {
        std::cout << "The methodDef is private, please check it." << std::endl;
        return false;
    }

    if (impl->MethodDefinitionKindConst(context, methodDef) !=
        Es2pandaMethodDefinitionKind::METHOD_DEFINITION_KIND_METHOD) {
        std::cout << "The methodDef has wrong method definition kind." << std::endl;
        return false;
    }

    if (impl->MethodDefinitionIsConstructorConst(context, methodDef)) {
        std::cout << "The methodDef should't be constructor method." << std::endl;
        return false;
    }

    if (impl->MethodDefinitionIsExtensionMethodConst(context, methodDef)) {
        std::cout << "The methodDef should't be extension method." << std::endl;
        return false;
    }

    return true;
}

static bool CheckFuntionExpression(es2panda_Context *context, es2panda_AstNode *funcExpr)
{
    if (!impl->IsFunctionExpression(funcExpr)) {
        std::cout << "funcExpr should be function expression." << std::endl;
        return false;
    }

    es2panda_AstNode *idNode = impl->FunctionExpressionId(context, funcExpr);
    if (idNode != nullptr) {
        std::cout << "funcExpr should be nullptr." << std::endl;
        return false;
    }

    if (!impl->FunctionExpressionIsAnonymousConst(context, funcExpr)) {
        std::cout << "funcExpr should be anonymous function expression." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the properties related to the main function node
 */
static bool Check(es2panda_Context *context)
{
    auto ast = impl->ProgramAst(context, impl->ContextProgram(context));
    ctx = context;

    std::cout << impl->AstNodeDumpJSONConst(context, ast) << std::endl << std::endl;
    impl->AstNodeIterateConst(context, ast, FindLet);
    impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }

    es2panda_AstNode *mainFuncDef = impl->AstNodeParent(context, impl->AstNodeParent(context, mainScriptFunc));
    if (!CheckFuntionDefinition(context, mainFuncDef)) {
        return false;
    }

    const es2panda_AstNode *funcExprConst = impl->FunctionExpressionFunctionConst(context, mainFuncDef);
    if (!impl->IsFunctionExpression(const_cast<es2panda_AstNode *>(funcExprConst))) {
        std::cout << "The funcExpr should be function expression." << std::endl;
        return false;
    }
    es2panda_AstNode *funcExpr = impl->FunctionExpressionFunction(context, mainFuncDef);
    if (!CheckFuntionExpression(context, funcExpr)) {
        return false;
    }

    return true;
}

/*
 *   The function expression identifier is changed from "foo" to "test"
 */
static bool TestFunctionExpressionHandle(es2panda_Context *context)
{
    if (!Check(context)) {
        return false;
    }

    // create
    es2panda_AstNode *body = impl->CreateBlockStatement(ctx, nullptr, 0);
    es2panda_AstNode *scriptFunction = impl->CreateScriptFunction(
        ctx, body,
        impl->CreateFunctionSignature(ctx, nullptr, nullptr, 0, impl->CreateETSPrimitiveType(ctx, PRIMITIVE_TYPE_VOID),
                                      false),
        SCRIPT_FUNCTION_FLAGS_NONE, MODIFIER_FLAGS_NONE);
    impl->AstNodeSetParent(ctx, body, scriptFunction);
    es2panda_AstNode *ident = impl->CreateIdentifier1(ctx, const_cast<char *>("foo"));
    impl->ScriptFunctionSetIdent(ctx, scriptFunction, ident);
    impl->AstNodeSetParent(ctx, ident, scriptFunction);
    es2panda_AstNode *functionExpression = impl->CreateFunctionExpression(ctx, scriptFunction);

    impl->AstNodeSetParent(ctx, scriptFunction, functionExpression);

    // update
    es2panda_AstNode *newIdent = impl->CreateIdentifier1(ctx, const_cast<char *>("test"));
    impl->ScriptFunctionSetIdent(ctx, scriptFunction, newIdent);
    impl->AstNodeSetParent(ctx, newIdent, scriptFunction);
    es2panda_AstNode *newFunctionExpression =
        impl->UpdateFunctionExpression(context, functionExpression, scriptFunction);
    impl->AstNodeSetParent(ctx, scriptFunction, newFunctionExpression);

    return true;
}

/*
 *   The function expression with named identifier "foo" is changed to "add"
 */
static bool TestFunctionExpressionHandleWithNamedIdentifier(es2panda_Context *context)
{
    // create
    es2panda_AstNode *body = impl->CreateBlockStatement(ctx, nullptr, 0);
    es2panda_AstNode *scriptFunction = impl->CreateScriptFunction(
        ctx, body,
        impl->CreateFunctionSignature(ctx, nullptr, nullptr, 0, impl->CreateETSPrimitiveType(ctx, PRIMITIVE_TYPE_VOID),
                                      false),
        SCRIPT_FUNCTION_FLAGS_NONE, MODIFIER_FLAGS_NONE);
    impl->AstNodeSetParent(ctx, body, scriptFunction);
    es2panda_AstNode *ident = impl->CreateIdentifier1(ctx, const_cast<char *>("foo"));
    impl->ScriptFunctionSetIdent(ctx, scriptFunction, ident);
    impl->AstNodeSetParent(ctx, ident, scriptFunction);

    es2panda_AstNode *ident1 = impl->CreateIdentifier1(ctx, const_cast<char *>("test1"));
    es2panda_AstNode *functionExpression = impl->CreateFunctionExpression1(ctx, ident1, scriptFunction);
    impl->AstNodeSetParent(ctx, scriptFunction, functionExpression);

    // update
    es2panda_AstNode *newIdent2 = impl->CreateIdentifier1(ctx, const_cast<char *>("add"));
    impl->ScriptFunctionSetIdent(ctx, scriptFunction, newIdent2);
    impl->AstNodeSetParent(ctx, newIdent2, scriptFunction);
    es2panda_AstNode *newFunctionExpression2 =
        impl->UpdateFunctionExpression1(context, functionExpression, newIdent2, scriptFunction);
    impl->AstNodeSetParent(ctx, scriptFunction, newFunctionExpression2);

    return true;
}

/*
 *   Test creating and updating big int literals
 */
static bool TestBigIntLiteral(es2panda_Context *context)
{
    char literalStr[] = "987864646774643";
    es2panda_AstNode *literalNode = impl->CreateBigIntLiteral(context, literalStr);
    if (!impl->IsBigIntLiteral(literalNode)) {
        std::cout << "The literalNode is not big int literal." << std::endl;
        return false;
    }

    auto literal = impl->BigIntLiteralStrConst(context, literalNode);
    if (literal == nullptr) {
        std::cout << "BigIntLiteralStrConst returns literal with nullptr." << std::endl;
        return false;
    }

    char newLiteralStr[] = "123456897";
    es2panda_AstNode *updateNode = impl->UpdateBigIntLiteral(context, literalNode, newLiteralStr);
    auto newLiteral = impl->BigIntLiteralStrConst(context, updateNode);
    if (newLiteral == nullptr) {
        std::cout << "BigIntLiteralStrConst returns newLiteral with nullptr." << std::endl;
        return false;
    }

    if (strcmp(literal, newLiteral) == 0) {
        std::cout << "BigIntLiteralStrConst failed." << std::endl;
    }

    return true;
}

/*
 *   Test the creation and updating of Boolean literals
 */
static bool TestBooleanLiteral(es2panda_Context *context)
{
    es2panda_AstNode *boolNode = impl->CreateBooleanLiteral(context, true);
    if (boolNode == nullptr) {
        std::cout << "create boolean literal failed." << std::endl;
        return false;
    }

    if (!impl->IsBooleanLiteral(boolNode)) {
        std::cout << "boolNode is not a BooleanLiteral." << std::endl;
        return false;
    }

    if (!impl->BooleanLiteralValueConst(context, boolNode)) {
        std::cout << "BooleanLiteralValueConst returns wrong value." << std::endl;
        return false;
    }

    es2panda_AstNode *updateBoolNode = impl->UpdateBooleanLiteral(context, boolNode, false);
    if (boolNode == nullptr) {
        std::cout << "create boolean literal failed." << std::endl;
        return false;
    }

    if (impl->BooleanLiteralValueConst(context, updateBoolNode)) {
        std::cout << "BooleanLiteralValueConst returns wrong value after updating." << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test creating and updating null literals
 */
static bool TestNullLiteral(es2panda_Context *context)
{
    es2panda_AstNode *nullLiteralNode = impl->CreateNullLiteral(context);
    if (!nullLiteralNode) {
        std::cout << "The nullLiteralNode is nullptr" << std::endl;
        return false;
    }
    if (!impl->IsNullLiteral(nullLiteralNode)) {
        std::cout << "The nullLiteralNode is't  NullLiteral type." << std::endl;
        return false;
    }

    es2panda_AstNode *updateNode = impl->UpdateNullLiteral(context, nullLiteralNode);
    if (!updateNode) {
        std::cout << "The updateNode is nullptr" << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test the creation and updating of character literals
 */
static bool TestCharLiteral(es2panda_Context *context)
{
    const char16_t u16char = u'A';
    es2panda_AstNode *charNode = impl->CreateCharLiteral1(context, u16char);
    if (!impl->IsCharLiteral(charNode)) {
        std::cout << "The charNode is not a CharLiteral." << std::endl;
        return false;
    }

    char16_t newU16char = u'B';
    es2panda_AstNode *updateCharNode = impl->UpdateCharLiteral1(context, charNode, newU16char);
    if (!updateCharNode) {
        return false;
    }

    return true;
}

/*
 *   Test the creation of numeric literals
 */
static bool TestNumberLiteral(es2panda_Context *context)
{
    if (context == nullptr) {
        return false;
    }

    auto *floatNode = impl->CreateNumberLiteral3(ctx, 3.0);
    if (floatNode == nullptr) {
        return false;
    }

    if (!impl->IsNumberLiteral(floatNode)) {
        std::cout << "The node is not a number literal." << std::endl;
        return false;
    }

    return true;
}

/*
 *  1. Test creating and updating empty string literals. And getting string literals.
 *  2. Test creating and updating named string literals.
 */
static bool TestStringLiteral(es2panda_Context *context)
{
    es2panda_AstNode *stringNode = impl->CreateStringLiteral(context);
    if (!stringNode) {
        std::cout << "The stringNode is nullptr." << std::endl;
        return false;
    }

    if (!impl->IsStringLiteral(stringNode)) {
        std::cout << "The stringNode is not StringLiteral." << std::endl;
        return false;
    }

    auto stringLiteral = impl->StringLiteralStrConst(context, stringNode);
    if (stringLiteral == nullptr) {
        std::cout << "The stringLiteral is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *updateNode = impl->UpdateStringLiteral(context, stringNode);
    if (!updateNode) {
        std::cout << "The updateNode is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *stringNode2 = impl->CreateStringLiteral1(context, const_cast<char *>("test"));
    if (!stringNode2) {
        std::cout << "The stringNode2 is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *updateNode2 = impl->UpdateStringLiteral1(context, stringNode2, const_cast<char *>("foo"));
    if (!updateNode2) {
        std::cout << "The updateNode2 is nullptr." << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test the creation of undefined literals
 */
static bool TestUndefinedLiteral(es2panda_Context *context)
{
    es2panda_AstNode *undefNode = impl->CreateUndefinedLiteral(context);
    if (undefNode == nullptr) {
        std::cout << "The undefNode is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *udpateUndefNode = impl->UpdateUndefinedLiteral(context, undefNode);
    if (udpateUndefNode == nullptr) {
        std::cout << "The udpateUndefNode is nullptr." << std::endl;
        return false;
    }
    return true;
}

/*
 *   Test the creation and update of ETSNullType
 */
static bool TestETSNullType(es2panda_Context *context)
{
    es2panda_AstNode *nullTypeNode = impl->CreateETSNullTypeIr(context);
    if (nullTypeNode == nullptr) {
        std::cout << "The nullTypeNode is nullptr." << std::endl;
        return false;
    }

    if (!impl->IsETSNullType(nullTypeNode)) {
        std::cout << "The nullTypeNode is't  ETSNullType." << std::endl;
        return false;
    }

    es2panda_AstNode *updateNode = impl->UpdateETSNullTypeIr(context, nullTypeNode);
    if (updateNode == nullptr) {
        std::cout << "The updateNode is nullptr." << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test the creation and update of ETSUndefinedType
 */
static bool TestETSUndefinedType(es2panda_Context *context)
{
    es2panda_AstNode *undefinedTypeNode = impl->CreateETSUndefinedTypeIr(context);
    if (undefinedTypeNode == nullptr) {
        std::cout << "the undefinedTypeNode is nullptr." << std::endl;
        return false;
    }

    if (!impl->IsETSUndefinedType(undefinedTypeNode)) {
        std::cout << "The undefinedTypeNode is't  ETSUndefinedType." << std::endl;
        return false;
    }

    es2panda_AstNode *updateNode = impl->UpdateETSUndefinedTypeIr(context, undefinedTypeNode);
    if (updateNode == nullptr) {
        std::cout << "The updateNode is nullptr." << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test the creation and update of NumberLiteralType
 */
static bool TestNumberLiteralType(es2panda_Context *context)
{
    es2panda_AstNode *undefinedTypeNode = impl->CreateETSUndefinedTypeIr(context);
    if (undefinedTypeNode == nullptr) {
        std::cout << "The undefinedTypeNode is nullptr." << std::endl;
        return false;
    }

    if (!impl->IsETSUndefinedType(undefinedTypeNode)) {
        std::cout << "The undefinedTypeNode is't  ETSUndefinedType." << std::endl;
        return false;
    }

    es2panda_AstNode *updateNode = impl->UpdateETSUndefinedTypeIr(context, undefinedTypeNode);
    if (updateNode == nullptr) {
        std::cout << "The updateNode is nullptr." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Various testing entrances
 */
static bool UtTest(es2panda_Context *context)
{
    if (!TestFunctionExpressionHandle(context)) {
        return false;
    }

    if (!TestFunctionExpressionHandleWithNamedIdentifier(context)) {
        return false;
    }

    if (!TestBigIntLiteral(context)) {
        return false;
    }

    if (!TestBooleanLiteral(context)) {
        return false;
    }

    if (!TestCharLiteral(context)) {
        return false;
    }

    if (!TestNullLiteral(context)) {
        return false;
    }

    if (!TestNumberLiteral(context)) {
        return false;
    }

    if (!TestStringLiteral(context)) {
        return false;
    }

    if (!TestUndefinedLiteral(context)) {
        return false;
    }

    if (!TestETSNullType(context)) {
        return false;
    }

    if (!TestETSUndefinedType(context)) {
        return false;
    }

    if (!TestNumberLiteralType(context)) {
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
    impl = GetImpl();

    const char **args = const_cast<const char **>(&(argv[1]));
    std::cout << args << std::endl;
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!UtTest(context)) {
        std::cerr << "Fail to execute on AfterBind phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
    CheckForErrors("ASM", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    CheckForErrors("BIN", context);
    if (impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }

    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
