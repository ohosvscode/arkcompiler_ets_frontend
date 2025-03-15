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
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 * es2panda_AstNode *(*CreateIdentifier)(es2panda_Context *context);
 *   es2panda_AstNode *(*UpdateIdentifier)(es2panda_Context *context, es2panda_AstNode *original);
 *   es2panda_AstNode *(*CreateIdentifier1)(es2panda_Context *context, char *name);
 *   es2panda_AstNode *(*UpdateIdentifier1)(es2panda_Context *context, es2panda_AstNode *original, char *name);
 *   es2panda_AstNode *(*CreateIdentifier2)(es2panda_Context *context, char *name, es2panda_AstNode *typeAnnotation);
 *   es2panda_AstNode *(*UpdateIdentifier2)(es2panda_Context *context, es2panda_AstNode *original, char *name,
 *                                          es2panda_AstNode *typeAnnotation);
 *   const char *(*IdentifierNameConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*IdentifierSetName)(es2panda_Context *context, es2panda_AstNode *classInstance, char *newName);
 *   es2panda_AstNode *(*IdentifierDecoratorsConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                  size_t *returnTypeLen);
 *   bool (*IdentifierIsErrorPlaceHolderConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*IdentifierIsOptionalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*IdentifierSetOptional)(es2panda_Context *context, es2panda_AstNode *classInstance, bool optional);
 *   bool (*IdentifierIsReferenceConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*IdentifierIsTdzConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*IdentifierSetTdz)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*IdentifierSetAccessor)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*IdentifierIsAccessorConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*IdentifierSetMutator)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*IdentifierIsMutatorConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*VariableDeclarationDeclaratorsConst)(es2panda_Context *context,
 *                                                             es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *   es2panda_AstNode *(*VariableDeclaratorInit)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*VariableDeclaratorId)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*UpdateVariableDeclaration)(es2panda_Context *context, es2panda_AstNode *original,
 *       Es2pandaVariableDeclarationKind kind, es2panda_AstNode **declarators, size_t declaratorsLen);
 *   bool (*IsVariableDeclaration)(es2panda_AstNode *ast);
 *   void (*AstNodeIterateConst)(es2panda_Context *context, es2panda_AstNode *classInstance, NodeTraverser cb);
 *   bool (*IsMethodDefinition)(es2panda_AstNode *ast);
 *   es2panda_AstNode *(*MethodDefinitionFunction)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   char *(*IdentifierName)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ScriptFunctionId)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*AstNodeSetParent)(es2panda_Context *context, es2panda_AstNode *classInstance, es2panda_AstNode *parent);
 *   char *(*AstNodeDumpJSONConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ScriptFunctionBody)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*CreateIdentifier1)(es2panda_Context *context, char *name);
 *   es2panda_AstNode *(*CreateVariableDeclarator1)(es2panda_Context *context, Es2pandaVariableDeclaratorFlag flag,
 *                                                  es2panda_AstNode *ident, es2panda_AstNode *init);
 *   es2panda_AstNode *(*VariableDeclaratorInit)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*VariableDeclarationDeclaratorsConst)(es2panda_Context *context,
 *                                                             es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *   void (*BlockStatementSetStatements)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                       es2panda_AstNode **statementList, size_t statementListLen);
 *   void (*AstNodeForEach)(es2panda_AstNode *ast, void (*func)(es2panda_AstNode *, void *), void *arg);
 *   es2panda_Scope *(*AstNodeRebind)(es2panda_Context *ctx, es2panda_AstNode *node);
 *   void *(*AllocMemory)(es2panda_Context *context, size_t numberOfElements, size_t sizeOfElement);
 *   es2panda_AstNode *(*ProgramAst)(es2panda_Program *program);
 *   es2panda_Program *(*ContextProgram)(es2panda_Context *context);
 *   char *(*AstNodeDumpEtsSrcConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_Config *(*CreateConfig)(int argc, char const *const *argv);
 *   es2panda_Context *(*CreateContextFromString)(es2panda_Config *config, const char *source, char const *file_name);
 *   es2panda_Context *(*ProceedToState)(es2panda_Context *context, es2panda_ContextState state);
 *   es2panda_ContextState (*ContextState)(es2panda_Context *context);
 *   void (*DestroyConfig)(es2panda_Config *config);
 *
 */
static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { \nlet a = 5;\n }");

static es2panda_AstNode *letStatement = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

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
        std::string("main") != impl->IdentifierName(ctx, impl->ScriptFunctionId(ctx, scriptFunc))) {
        return;
    }
    mainScriptFunc = scriptFunc;
}

/*
 *  Test the identifier properties related to the main function node
 *  Change the optional attribute from false to true, and finally restore the original value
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
    if (impl->IdentifierIsOptionalConst(context, mainFuncDef)) {
        std::cout << "The main function defines that the Optional attribute of a node should be false." << std::endl;
        return false;
    }

    impl->IdentifierSetOptional(context, mainFuncDef, true);
    if (!impl->IdentifierIsOptionalConst(context, mainFuncDef)) {
        std::cout << "MainFuncDef failed to update optional attribute" << std::endl;
        return false;
    }

    impl->IdentifierSetOptional(context, mainFuncDef, false);

    return true;
}

/*
 *  Test creating and updating default identifiers
 */
static bool TestIdentifierDefault(es2panda_Context *context)
{
    if (!Check(context)) {
        return false;
    }

    es2panda_AstNode *identNode = impl->CreateIdentifier(context);
    if (identNode == nullptr) {
        std::cout << "The identNode is nullptr." << std::endl;
        return false;
    }

    if (std::string(impl->IdentifierName(context, identNode)) != "*ERROR_LITERAL*") {
        std::cout << "The default identifier is wrong." << std::endl;
        return false;
    }

    es2panda_AstNode *updateNode = impl->UpdateIdentifier(context, identNode);
    if (updateNode == nullptr) {
        std::cout << "The updateNode is nullptr." << std::endl;
        return false;
    }

    impl->IdentifierSetName(context, identNode, const_cast<char *>("foo"));
    if (std::string(impl->IdentifierNameConst(context, identNode)) != "foo") {
        std::cout << "The identifier failed to set new name." << std::endl;
        return false;
    }

    if (impl->IdentifierIsTdzConst(context, identNode)) {
        std::cout << "The identifier flag of identNode should not be TDZ by default." << std::endl;
        return false;
    }

    impl->IdentifierSetTdz(context, identNode);
    if (!impl->IdentifierIsTdzConst(context, identNode)) {
        std::cout << "The identifier failed to set Tdz." << std::endl;
        return false;
    }

    if (!impl->IdentifierIsReferenceConst(context, identNode)) {
        std::cout << "The reference attribute of identNode should not false." << std::endl;
        return false;
    }

    size_t n = 0;
    es2panda_AstNode **deciratirs = impl->IdentifierDecoratorsConst(context, identNode, &n);
    if (deciratirs == nullptr) {
        return false;
    }

    if (!impl->IdentifierIsErrorPlaceHolderConst(context, identNode)) {
        std::cout << "The identifier flag of identNode should be ErrorPlaceHolder by default." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test part of identifiers C APIs
 */
static bool TestNamedIdentifierEX(es2panda_Context *context, es2panda_AstNode *identNode)
{
    if (impl->IdentifierIsAnnotationUsageConst(context, identNode)) {
        std::cout << "The identNode is't annotation usage by default." << std::endl;
        return false;
    }

    impl->IdentifierSetAnnotationUsage(context, identNode);

    es2panda_AstNode *plusNode = impl->CreateIdentifier1(context, const_cast<char *>("plus"));
    if (identNode == nullptr) {
        std::cout << "The plusNode is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *cloneNode = impl->IdentifierCloneReference(context, identNode, plusNode);
    if (cloneNode == nullptr) {
        std::cout << "The cloneNode is nullptr." << std::endl;
        return false;
    }

    es2panda_ValidationInfo *validationInfoNode = impl->IdentifierValidateExpression(context, identNode);
    if (validationInfoNode == nullptr) {
        std::cout << "The validationInfoNode is nullptr." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test creating and updating named identifiers
 */
static bool TestNamedIdentifier(es2panda_Context *context)
{
    es2panda_AstNode *identNode = impl->CreateIdentifier1(context, const_cast<char *>("add"));
    if (identNode == nullptr) {
        std::cout << "The identNode is nullptr." << std::endl;
        return false;
    }
    es2panda_AstNode *updateNode = impl->UpdateIdentifier1(context, identNode, const_cast<char *>("minus"));
    if (updateNode == nullptr) {
        std::cout << "The updateNode is nullptr." << std::endl;
        return false;
    }

    if (impl->IdentifierIsAccessorConst(context, identNode)) {
        std::cout << "The identNode is't accessor by default." << std::endl;
        return false;
    }
    impl->IdentifierSetAccessor(context, identNode);
    if (impl->IdentifierIsMutatorConst(context, identNode)) {
        std::cout << "The identNode is't mutator by default." << std::endl;
        return false;
    }
    impl->IdentifierSetMutator(context, identNode);
    if (impl->IdentifierIsReceiverConst(context, identNode)) {
        std::cout << "The identNode is't receiver by default." << std::endl;
        return false;
    }
    if (impl->IdentifierIsReceiverConst(context, identNode)) {
        std::cout << "The identNode is't receiver by default." << std::endl;
        return false;
    }
    if (impl->IdentifierIsPrivateIdentConst(context, identNode)) {
        std::cout << "The identNode is private by default." << std::endl;
        return false;
    }
    impl->IdentifierSetPrivate(context, identNode, true);
    if (impl->IdentifierIsIgnoreBoxConst(context, identNode)) {
        std::cout << "The identNode is private by default." << std::endl;
        return false;
    }
    impl->IdentifierSetIgnoreBox(context, identNode);
    if (impl->IdentifierIsAnnotationDeclConst(context, identNode)) {
        std::cout << "The identNode is't annotation declaration by default." << std::endl;
        return false;
    }
    impl->IdentifierSetAnnotationDecl(context, identNode);
    if (!TestNamedIdentifierEX(context, identNode)) {
        return false;
    }

    return true;
}

/*
 *  Test creating and updating named identifiers with typeAnnotation
 */
static bool TestNamedIdentifierWithTypeAnnotation(es2panda_Context *context)
{
    es2panda_AstNode *typeNode = impl->CreateOpaqueTypeNode(context, impl->CreateLongType1(context, 10));
    es2panda_AstNode *identNode = impl->CreateIdentifier2(context, const_cast<char *>("add"), typeNode);
    if (identNode == nullptr) {
        std::cout << "The identNode is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *updateNode = impl->UpdateIdentifier2(context, identNode, const_cast<char *>("minus"), typeNode);
    if (updateNode == nullptr) {
        std::cout << "The updateNode is nullptr." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Various testing entrances
 */
static bool UTTest(es2panda_Context *context)
{
    if (!TestIdentifierDefault(context)) {
        return false;
    }

    if (!TestNamedIdentifier(context)) {
        return false;
    }

    if (!TestNamedIdentifierWithTypeAnnotation(context)) {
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

    if (!UTTest(context)) {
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
