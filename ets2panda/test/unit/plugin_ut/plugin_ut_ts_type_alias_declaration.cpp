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
#include <string_view>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeDumpJSONConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   ContextProgram
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart
 *   CreateIdentifier1
 *   CreateTSTypeAliasDeclaration
 *   DestroyConfig
 *   IdentifierName
 *   IsTSTypeAliasDeclaration
 *   ProgramAst
 *   TSTypeAliasDeclarationAnnotations
 *   TSTypeAliasDeclarationAnnotationsConst
 *   TSTypeAliasDeclarationDecoratorsConst
 *   TSTypeAliasDeclarationId
 *   TSTypeAliasDeclarationIdConst
 *   TSTypeAliasDeclarationTypeParameterTypesConst
 *   TSTypeAliasDeclarationTypeParamsConst
 *   UpdateTSTypeAliasDeclaration
 */

static std::string g_source(R"(
    type foo = number | string;
    type bar = foo | ((a: number, b: string) => void);
)");

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *g_findBarStatement = nullptr;
static es2panda_AstNode *g_findSumStatement = nullptr;
static es2panda_Context *g_ctx = nullptr;
es2panda_AstNode *g_parNode = nullptr;
es2panda_Context *g_newCtx = nullptr;
static bool g_isFound = false;

static void FindTSTypeAliasDeclaration(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSTypeAliasDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeAliasDeclaration);
        return;
    }

    if (std::string("bar") != g_impl->IdentifierName(g_ctx, g_impl->TSTypeAliasDeclarationId(g_ctx, ast))) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeAliasDeclaration);
        return;
    }

    g_findBarStatement = ast;
}

static void FindSumTSTypeAliasDeclaration(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSTypeAliasDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeAliasDeclaration);
        return;
    }

    if (std::string("Sum") != g_impl->IdentifierName(g_ctx, g_impl->TSTypeAliasDeclarationId(g_ctx, ast))) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeAliasDeclaration);
        return;
    }

    g_findSumStatement = ast;
}

/*
 *   Test the properties of existing TypeAliasDeclaration node
 */
static bool TestTypeAliasDeclarationEx(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *typeParams = g_impl->TSTypeAliasDeclarationTypeParamsConst(context, g_findBarStatement);
    if (typeParams) {
        std::cout << "The typeParams should be nullptr at default." << std::endl;
        return false;
    }

    size_t returnLen;
    g_impl->TSTypeAliasDeclarationTypeParameterTypesConst(context, g_findBarStatement, &returnLen);
    if (returnLen != 0) {
        std::cout << "Getting typeParamTypes should be failed." << std::endl;
        return false;
    }

    g_impl->TSTypeAliasDeclarationAnnotationsConst(context, g_findBarStatement, &returnLen);
    if (returnLen != 0) {
        std::cout << "Getting typeParamTypes should be failed." << std::endl;
        return false;
    }

    return true;
}
/*
 *   Test the properties of existing TypeAliasDeclaration node
 */
static bool TestTypeAliasDeclaration(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *id = g_impl->TSTypeAliasDeclarationId(context, g_findBarStatement);
    if (!id) {
        std::cout << "TSTypeAliasDeclarationId get id failed." << std::endl;
        return false;
    }

    if (strcmp(g_impl->IdentifierName(context, id), "bar") != 0) {
        std::cout << "Id should be bar." << std::endl;
        return false;
    }

    const es2panda_AstNode *idConst = g_impl->TSTypeAliasDeclarationIdConst(context, g_findBarStatement);
    if (!idConst) {
        std::cout << "TSTypeAliasDeclarationId get id failed." << std::endl;
        return false;
    }

    if (strcmp(g_impl->IdentifierName(context, const_cast<es2panda_AstNode *>(idConst)), "bar") != 0) {
        std::cout << "Id should be bar." << std::endl;
        return false;
    }

    size_t returnLen;
    es2panda_AstNode **anotations = g_impl->TSTypeAliasDeclarationAnnotations(context, g_findBarStatement, &returnLen);
    if (returnLen != 0) {
        std::cout << "Getting typeParamTypes should be failed." << std::endl;
        return false;
    }

    if (!anotations) {
        std::cout << "The anotations is nullptr at default." << std::endl;
        return false;
    }

    es2panda_AstNode **decoratorsConst =
        g_impl->TSTypeAliasDeclarationDecoratorsConst(context, g_findBarStatement, &returnLen);
    if (!decoratorsConst) {
        std::cout << "The decoratorsConst is nullptr at default." << std::endl;
        return false;
    }

    if (!TestTypeAliasDeclarationEx(context, ast)) {
        return false;
    }

    return true;
}

/*
 *   Test the creation function of TypeAliasDeclaration
 *   Create a TypeAliasDeclaration such as "type Sum = number;"
 */
static bool TestTypeAliasDeclarationCreate(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("number"));
    es2panda_AstNode *refPartNode = g_impl->CreateETSTypeReferencePart(context, varIdent, nullptr, nullptr);
    g_impl->AstNodeSetParent(context, varIdent, refPartNode);
    es2panda_AstNode *typeRefNode = g_impl->CreateETSTypeReference(context, refPartNode);
    g_impl->AstNodeSetParent(context, refPartNode, typeRefNode);

    es2panda_AstNode *id = g_impl->CreateIdentifier1(context, const_cast<char *>("Sum"));
    es2panda_AstNode *typeParams = nullptr;
    es2panda_AstNode *typeAliasNode = g_impl->CreateTSTypeAliasDeclaration(context, id, typeParams, typeRefNode);
    if (!typeAliasNode) {
        return false;
    }

    g_impl->AstNodeSetParent(context, id, typeAliasNode);
    g_impl->AstNodeSetParent(context, typeRefNode, typeAliasNode);

    auto program = g_impl->ContextProgram(g_ctx);
    auto root = g_impl->ProgramAst(g_ctx, program);
    AppendStatementToProgram(context, root, typeAliasNode);

    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find("Sum") == std::string::npos) {
        std::cout << "Fail to mount new tstypealiasdeclaration node to ast." << std::endl;
        return false;
    }
    std::cout << g_impl->AstNodeDumpJSONConst(context, ast) << std::endl;
    return true;
}

es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeAliasDeclaration(ast)) {
        es2panda_AstNode *nodeName = g_impl->TSTypeAliasDeclarationId(g_ctx, ast);
        if (strcmp(g_impl->IdentifierName(g_ctx, nodeName), "Sum") == 0) {
            es2panda_AstNode *newId = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Minus"));

            es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
            es2panda_AstNode *refPartNode = g_impl->CreateETSTypeReferencePart(g_ctx, varIdent, nullptr, nullptr);
            g_impl->AstNodeSetParent(g_ctx, varIdent, refPartNode);
            es2panda_AstNode *typeRefNode = g_impl->CreateETSTypeReference(g_ctx, refPartNode);
            g_impl->AstNodeSetParent(g_ctx, refPartNode, typeRefNode);

            es2panda_AstNode *aliasUpdate =
                g_impl->UpdateTSTypeAliasDeclaration(g_ctx, ast, newId, nullptr, typeRefNode);
            g_impl->AstNodeSetParent(g_ctx, newId, aliasUpdate);
            g_impl->AstNodeSetParent(g_ctx, typeRefNode, aliasUpdate);
            g_isFound = true;
            return aliasUpdate;
        }
    }

    return ast;
}

/*
 *   Test the update function of TSTypeAliasDeclaration
 *   Change a TypeAliasDeclaration from "type Sum = number;" to "type Minus = number;"
 */
static bool TestTypeAliasDeclarationUpdate(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindSumTSTypeAliasDeclaration);

    if (g_findSumStatement) {
        std::string expectedStr("Minus");
        auto programNode = g_impl->ProgramAst(context, g_impl->ContextProgram(context));

        g_impl->AstNodeTransformChildrenRecursively(context, programNode, Transform, const_cast<char *>("transform"));
        if (!g_isFound) {
            return TEST_ERROR_CODE;
        }

        std::string letStatement(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
        if (letStatement.find(expectedStr) == std::string::npos) {
            std::cout << "Fail to update Sum TSTypeAliasDeclaration node." << std::endl;
            return false;
        }
    }

    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSTypeAliasDeclaration);
    if (!g_findBarStatement) {
        return false;
    }

    if (!TestTypeAliasDeclaration(context, ast)) {
        return false;
    }

    if (!TestTypeAliasDeclarationCreate(context, ast)) {
        return false;
    }

    if (!TestTypeAliasDeclarationUpdate(context, ast)) {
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
    if (g_ctx == nullptr) {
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
