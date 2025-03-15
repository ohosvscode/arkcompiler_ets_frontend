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
 *   bool (*IsTSInterfaceDeclaration)(es2panda_AstNode *ast);
 *   es2panda_AstNode *(*TSInterfaceDeclarationBody)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*TSInterfaceDeclarationBodyConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TSInterfaceDeclarationId)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*TSInterfaceDeclarationIdConst)(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance);
 *   const char *(*TSInterfaceDeclarationInternalNameConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*TSInterfaceDeclarationSetInternalName)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                 char *internalName);
 *   bool (*TSInterfaceDeclarationIsStaticConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool (*TSInterfaceDeclarationIsFromExternalConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*TSInterfaceDeclarationTypeParamsConst)(es2panda_Context *context,
 *                                                                    es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TSInterfaceDeclarationTypeParams)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*TSInterfaceDeclarationExtends)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                       size_t *returnTypeLen);
 *   es2panda_AstNode **(*TSInterfaceDeclarationExtendsConst)(es2panda_Context *context,
 *       es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *   es2panda_AstNode **(*TSInterfaceDeclarationDecoratorsConst)(es2panda_Context *context,
 *       es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *   es2panda_AstNode *(*TSInterfaceDeclarationGetAnonClass)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TSInterfaceDeclarationGetAnonClassConst)(es2panda_Context *context,
 *                                                                es2panda_AstNode *classInstance);
 *
 */
static es2panda_Impl *impl = nullptr;

static auto source = std::string("function main() { let someValue: any = 'hello'; }");

static es2panda_AstNode *findStatement = nullptr;
static es2panda_Context *ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindIsTSInterfaceDeclaration(es2panda_AstNode *ast)
{
    if (!impl->IsTSInterfaceDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindIsTSInterfaceDeclaration);
        return;
    }
    findStatement = ast;
}

/*
 *  Test interface declaration part 2
 */
static bool TestTSInterfaceDeclarationEx(es2panda_Context *context)
{
    es2panda_AstNode *typeParams = impl->TSInterfaceDeclarationTypeParams(context, findStatement);
    if (typeParams != nullptr) {
        std::cout << "TSInterfaceDeclarationTypeParams is nullptr." << std::endl;
        return false;
    }

    // get extends
    size_t extendsSize;
    impl->TSInterfaceDeclarationExtends(context, findStatement, &extendsSize);
    if (extendsSize > 0) {
        std::cout << "TSInterfaceDeclarationExtends is nullptr." << std::endl;
        return false;
    }

    impl->TSInterfaceDeclarationExtendsConst(context, findStatement, &extendsSize);
    if (extendsSize > 0) {
        std::cout << "TSInterfaceDeclarationExtendsConst is nullptr." << std::endl;
        return false;
    }
    // Get Decorators
    impl->TSInterfaceDeclarationDecoratorsConst(context, findStatement, &extendsSize);
    if (extendsSize > 0) {
        std::cout << "TSInterfaceDeclarationDecoratorsConst is nullptr." << std::endl;
        return false;
    }
    // get annoymous class
    es2panda_AstNode *anonClass = impl->TSInterfaceDeclarationGetAnonClass(context, findStatement);
    if (anonClass != nullptr) {
        std::cout << "TSInterfaceDeclarationGetAnonClass is nullptr." << std::endl;
        return false;
    }

    const es2panda_AstNode *anonClassConst = impl->TSInterfaceDeclarationGetAnonClassConst(context, findStatement);
    if (anonClassConst != nullptr) {
        std::cout << "TSInterfaceDeclarationGetAnonClassConst is nullptr." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Test interface declaration part 1
 */
static bool TestTSInterfaceDeclaration(es2panda_Context *context)
{
    // get body of interface declaration
    es2panda_AstNode *body = impl->TSInterfaceDeclarationBody(context, findStatement);
    if (body == nullptr) {
        std::cout << "TSInterfaceDeclarationBody is nullptr." << std::endl;
        return false;
    }

    const es2panda_AstNode *bodyConst = impl->TSInterfaceDeclarationBodyConst(context, findStatement);
    if (bodyConst == nullptr) {
        std::cout << "TSInterfaceDeclarationBodyConst is nullptr." << std::endl;
        return false;
    }

    es2panda_AstNode *interfaceId = impl->TSInterfaceDeclarationId(context, findStatement);
    if (interfaceId == nullptr) {
        std::cout << "TSInterfaceDeclarationId is nullptr." << std::endl;
        return false;
    }

    const es2panda_AstNode *interfaceIdConst = impl->TSInterfaceDeclarationIdConst(context, findStatement);
    if (interfaceIdConst == nullptr) {
        std::cout << "TSInterfaceDeclarationIdConst is nullptr." << std::endl;
        return false;
    }
    // set internal name
    impl->TSInterfaceDeclarationSetInternalName(context, findStatement, const_cast<char *>("newInterface"));

    const char *interfaceNameConst = impl->TSInterfaceDeclarationInternalNameConst(context, findStatement);
    if (interfaceNameConst == nullptr) {
        std::cout << "TSInterfaceDeclarationInternalNameConst is nullptr." << std::endl;
        return false;
    }

    bool bStatic = impl->TSInterfaceDeclarationIsStaticConst(context, findStatement);
    // should not static const in this case
    if (bStatic) {
        std::cout << "TSInterfaceDeclarationIsStaticConst get value failed." << std::endl;
        return false;
    }

    bool bFromExternal = impl->TSInterfaceDeclarationIsFromExternalConst(context, findStatement);
    // should not from external in this case
    if (bFromExternal) {
        std::cout << "TSInterfaceDeclarationIsFromExternalConst get value failed." << std::endl;
        return false;
    }
    // get type params
    const es2panda_AstNode *typeParamsConst = impl->TSInterfaceDeclarationTypeParamsConst(context, findStatement);
    if (typeParamsConst != nullptr) {
        std::cout << "TSInterfaceDeclarationTypeParamsConst is nullptr." << std::endl;
        return false;
    }

    if (!TestTSInterfaceDeclarationEx(context)) {
        return false;
    }

    return true;
}

/*
 *  Various testing entrances
 */
static bool APIHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindIsTSInterfaceDeclaration);
    if (findStatement == nullptr) {
        return false;
    }
    if (!TestTSInterfaceDeclaration(context)) {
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
    auto context = impl->CreateContextFromFile(config, argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!APIHandle(context)) {
        std::cerr << "Fail to execute on AfterBind phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
