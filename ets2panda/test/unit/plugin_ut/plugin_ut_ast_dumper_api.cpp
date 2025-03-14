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
 *   es2panda_AstDumper *(*CreateAstDumper)(es2panda_Context *context, es2panda_AstNode *node, char *sourceCode);
 *   const char *(*AstDumperModifierToString)(es2panda_Context *context, es2panda_AstDumper *classInstance,
 *                                            Es2pandaModifierFlags flags);
 *   const char *(*AstDumperTypeOperatorToString)(es2panda_Context *context,
 *   es2panda_AstDumper *classInstance, Es2pandaTSOperatorType operatorType);
 *   char *(*AstDumperStrConst)(es2panda_Context *context, es2panda_AstDumper *classInstance);
 *   es2panda_AstNode *(*CreateTSEnumMember)(es2panda_Context *context, es2panda_AstNode *key, es2panda_AstNode *init);
 *   es2panda_AstNode *(*UpdateTSEnumMember)(es2panda_Context *context, es2panda_AstNode *original,
 *   es2panda_AstNode *key, es2panda_AstNode *init);
 *   es2panda_AstNode *(*CreateTSEnumMember1)(es2panda_Context *context, es2panda_AstNode *key, es2panda_AstNode *init,
 *                                            bool isGenerated);
 *   es2panda_AstNode *(*UpdateTSEnumMember1)(es2panda_Context *context, es2panda_AstNode *original,
 *   es2panda_AstNode *key, es2panda_AstNode *init, bool isGenerated);
 *   const es2panda_AstNode *(*TSEnumMemberKeyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TSEnumMemberKey)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*TSEnumMemberInitConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TSEnumMemberInit)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*TSEnumMemberIsGeneratedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   char *(*TSEnumMemberNameConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*IsTSEnumMember)(es2panda_AstNode *ast);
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
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    mainScriptFunc = scriptFunc;
}

static void changeParent(es2panda_AstNode *child)
{
    impl->AstNodeSetParent(newCtx, child, parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    newCtx = context;
    parNode = node;
    impl->AstNodeIterateConst(context, node, changeParent);
}

static bool getEnumMember(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    es2panda_AstNode *key = impl->TSEnumMemberKey(context, classInstance);
    if (key == nullptr) {
        std::cerr << "Failed to get updateMemberUp1 key." << std::endl;
        return false;
    }

    const es2panda_AstNode *key1 = impl->TSEnumMemberKeyConst(context, classInstance);
    if (key1 == nullptr) {
        std::cerr << "Failed to get updateMemberUp1 const key." << std::endl;
        return false;
    }

    const es2panda_AstNode *cInit = impl->TSEnumMemberInitConst(context, classInstance);
    if (cInit == nullptr) {
        std::cerr << "Failed to get updateMemberUp1 const init." << std::endl;
        return false;
    }

    es2panda_AstNode *cInit1 = impl->TSEnumMemberInit(context, classInstance);
    if (cInit1 == nullptr) {
        std::cerr << "Failed to get updateMemberUp1 const init1." << std::endl;
        return false;
    }

    if (impl->TSEnumMemberIsGeneratedConst(context, classInstance) == false) {
        std::cerr << "Failed to TSEnumMemberIsGeneratedConst." << std::endl;
        return false;
    }

    return true;
}

static bool TSEnumMemberHandle(es2panda_Context *context)
{
    auto *number = impl->CreateNumberLiteral(context, 1);
    es2panda_AstNode *keyUp = reinterpret_cast<es2panda_AstNode *>(number);
    const char *stringName = "1";
    es2panda_AstNode *initUp = impl->CreateStringLiteral1(context, const_cast<char *>(stringName));
    es2panda_AstNode *memberUp = impl->CreateTSEnumMember(context, keyUp, initUp);
    if (memberUp == nullptr) {
        std::cerr << "Failed to create TSEnumMember type node." << std::endl;
        return false;
    }

    if (!impl->IsTSEnumMember(memberUp)) {
        std::cerr << "not is IsTSEnumMember." << std::endl;
        return false;
    }
    auto *number1 = impl->CreateNumberLiteral(context, 2);
    es2panda_AstNode *keyUp1 = reinterpret_cast<es2panda_AstNode *>(number1);

    const char *stringName1 = "2";
    es2panda_AstNode *initUp1 = impl->CreateStringLiteral1(context, const_cast<char *>(stringName1));
    es2panda_AstNode *updateMemberUp = impl->UpdateTSEnumMember(context, memberUp, keyUp1, initUp1);
    if (updateMemberUp == nullptr) {
        std::cerr << "Failed to update updateMemberUp type node." << std::endl;
        return false;
    }

    es2panda_AstNode *memberUp1 = impl->CreateTSEnumMember1(context, keyUp1, initUp1, true);
    if (memberUp1 == nullptr) {
        std::cerr << "Failed to create TSEnumMember type node." << std::endl;
        return false;
    }

    es2panda_AstNode *updateMemberUp1 = impl->UpdateTSEnumMember1(context, memberUp1, keyUp, initUp, true);
    if (updateMemberUp1 == nullptr) {
        std::cerr << "Failed to update updateMemberUp1 type node." << std::endl;
        return false;
    }

    if (getEnumMember(context, memberUp1) == false) {
        std::cerr << "Failed to getEnumMember." << std::endl;
        return false;
    }

    return true;
}

static bool AstDumperHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }

    char *sourceCode = const_cast<char *>("const x = 42;");

    es2panda_AstDumper *dumper = impl->CreateAstDumper(context, letStatement, sourceCode);
    if (dumper == nullptr) {
        std::cerr << "Failed to create es2panda_AstDumper type node." << std::endl;
        return false;
    }

    Es2pandaModifierFlags flags = MODIFIER_FLAGS_ALL;
    const char *modifierStr = impl->AstDumperModifierToString(context, dumper, flags);
    if (modifierStr) {
        std::cout << "modifierStr:" << modifierStr << std::endl;
    } else {
        return false;
    }

    Es2pandaTSOperatorType operatorType = TS_OPERATOR_TYPE_READONLY;
    const char *operatorStr = impl->AstDumperTypeOperatorToString(context, dumper, operatorType);
    if (operatorStr) {
        std::cout << "operatorStr:" << operatorStr << std::endl;
    } else {
        return false;
    }

    char *strConst = impl->AstDumperStrConst(context, dumper);
    if (strConst) {
        std::cout << "strConst:" << strConst << std::endl;
    } else {
        return false;
    }

    if (!TSEnumMemberHandle(context)) {
        return false;
    }
    impl->AstNodeForEach(Ast, SetRightParent, context);

    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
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
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!AstDumperHandle(context)) {
        std::cerr << "FAILED TO execute on AfterBind phase" << std::endl;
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
    impl->DestroyContext(context);
    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
