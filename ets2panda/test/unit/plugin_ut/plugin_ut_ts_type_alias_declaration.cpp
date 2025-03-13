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
 *   es2panda_AstNode *(*TSInterfaceDeclarationBody)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*TSInterfaceDeclarationBodyConst)(es2panda_Context *context, es2panda_AstNode
 * *classInstance); es2panda_AstNode *(*TSInterfaceDeclarationId)(es2panda_Context *context, es2panda_AstNode
 * *classInstance); const es2panda_AstNode *(*TSInterfaceDeclarationIdConst)(es2panda_Context *context, es2panda_AstNode
 * *classInstance); const char *(*TSInterfaceDeclarationInternalNameConst)(es2panda_Context *context, es2panda_AstNode
 * *classInstance); void (*TSInterfaceDeclarationSetInternalName)(es2panda_Context *context, es2panda_AstNode
 * *classInstance, char *internalName); bool (*TSInterfaceDeclarationIsStaticConst)(es2panda_Context *context,
 * es2panda_AstNode *classInstance); bool (*TSInterfaceDeclarationIsFromExternalConst)(es2panda_Context *context,
 * es2panda_AstNode *classInstance); const es2panda_AstNode *(*TSInterfaceDeclarationTypeParamsConst)(es2panda_Context
 * *context, es2panda_AstNode *classInstance); es2panda_AstNode *(*TSInterfaceDeclarationTypeParams)(es2panda_Context
 * *context, es2panda_AstNode *classInstance); es2panda_AstNode **(*TSInterfaceDeclarationExtends)(es2panda_Context
 * *context, es2panda_AstNode *classInstance, size_t *returnTypeLen); es2panda_AstNode
 * **(*TSInterfaceDeclarationExtendsConst)(es2panda_Context *context, es2panda_AstNode *classInstance, size_t
 * *returnTypeLen); es2panda_AstNode **(*TSInterfaceDeclarationDecoratorsConst)(es2panda_Context *context,
 * es2panda_AstNode *classInstance, size_t *returnTypeLen); es2panda_AstNode
 * *(*TSInterfaceDeclarationGetAnonClass)(es2panda_Context *context, es2panda_AstNode *classInstance); es2panda_AstNode
 * *(*TSInterfaceDeclarationGetAnonClassConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *
 */
static es2panda_Impl *impl = nullptr;
static auto source = std::string("function main() { let someValue: any = 'hello'; }");
static es2panda_AstNode *findStatement = nullptr;
static es2panda_Context *ctx = nullptr;
es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindTSTypeAliasDeclaration(es2panda_AstNode *ast)
{
    if (!impl->IsTSTypeAliasDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindTSTypeAliasDeclaration);
        return;
    }
    findStatement = ast;
}

static bool TestTypeAliasDeclaration(es2panda_Context *context)
{
    es2panda_AstNode *id = impl->TSTypeAliasDeclarationId(context, findStatement);
    if (id == nullptr) {
        std::cout << "TSTypeAliasDeclarationId get id failure." << std::endl;
        return false;
    }
    const es2panda_AstNode *idConst = impl->TSTypeAliasDeclarationIdConst(context, findStatement);
    if (idConst == nullptr) {
        std::cout << "TSTypeAliasDeclarationId get id failure." << std::endl;
        return false;
    }
    es2panda_AstNode *typeParams = impl->TSTypeAliasDeclarationTypeParamsConst(context, findStatement);
    if (typeParams != nullptr) {
        std::cout << "typeParams " << impl->AstNodeDumpJSONConst(context, typeParams) << std::endl;
    }

    size_t returnLen;
    es2panda_AstNode **decoratorsConst =
        impl->TSTypeAliasDeclarationDecoratorsConst(context, findStatement, &returnLen);
    if (returnLen > 0) {
        std::cout << "decoratorsConst " << impl->AstNodeDumpJSONConst(context, *decoratorsConst) << std::endl;
        return false;
    }

    impl->TSTypeAliasDeclarationTypeParameterTypesConst(context, findStatement, &returnLen);
    if (returnLen > 0) {
        std::cout << "get typeParamTypes succssful" << std::endl;
        return false;
    }
    return true;
}

static bool APIHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindTSTypeAliasDeclaration);
    if (findStatement == nullptr) {
        return false;
    }
    if (!TestTypeAliasDeclaration(context)) {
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
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!APIHandle(context)) {
        std::cerr << "FAILED TO execute on AfterBind phase" << std::endl;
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
