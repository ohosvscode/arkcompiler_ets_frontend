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
#include <cstddef>
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/* *
 * Covered C API List:
 * CreateIntType1
 * CreateOpaqueTypeNode
 * UpdateOpaqueTypeNode
 * CreateOpaqueTypeNode1
 * UpdateOpaqueTypeNode1
 * ProgramAst
 * ContextProgram
 * AstNodeDumpEtsSrcConst
 * CreateContextFromString
 * ProceedToState
 * ContextState
 * CreateConfig
 * DestroyConfig
 * AstNodeSetParent
 * AstNodeIterateConst
 * AstNodeForEach
 * CreateIdentifier1
 * IsTSTypeAliasDeclaration
 * TSTypeAliasDeclarationId
 * IdentifierName
 * TSTypeAliasDeclarationSetTsTypeAnnotation
 * BlockStatementStatementsConst
 * BlockStatementSetStatements
 * AllocMemory
 * CreateTSTypeAliasDeclaration
 * TSTypeAliasDeclarationTypeAnnotationConst
 */
static es2panda_Impl *g_impl = nullptr;
static auto g_source = std::string("type OpaqueType = int; let AAOpaqueType: OpaqueType;");
static es2panda_AstNode *g_opaqueTypeAliasNode = nullptr;
static es2panda_Context *g_ctx = nullptr;
es2panda_AstNode *g_parNode = nullptr;
es2panda_Context *g_newCtx = nullptr;

static void FindOpaqueTypeAlias(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSTypeAliasDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindOpaqueTypeAlias);
        return;
    }
    es2panda_AstNode *id = g_impl->TSTypeAliasDeclarationId(g_ctx, ast);
    char *name = g_impl->IdentifierName(g_ctx, id);
    if (name != nullptr && std::string(name) == "OpaqueType") {
        g_opaqueTypeAliasNode = ast;
    } else {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindOpaqueTypeAlias);
    }
}

static void changeParent(es2panda_AstNode *child)
{
    g_impl->AstNodeSetParent(g_newCtx, child, g_parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    g_newCtx = context;
    g_parNode = node;
    g_impl->AstNodeIterateConst(context, node, changeParent);
}

static bool IsKeyInStr(const std::string &str, const std::string &key)
{
    return str.find(key) != std::string::npos;
}

/*
 * Test export specifier declaration
 * alter "type OpaqueType = int; let AAOpaqueType: OpaqueType;" to
 * "type OpaqueType = double;type BBOpaqueType = int;""
 */

static bool OpaqueHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_opaqueTypeAliasNode = nullptr;
    g_impl->AstNodeIterateConst(context, ast, FindOpaqueTypeAlias);
    if (g_opaqueTypeAliasNode == nullptr) {
        std::cerr << "Failed to find OpaqueType alias node!" << std::endl;
        return false;
    }
    es2panda_Type *doubleType = g_impl->CreateDoubleType(context);
    const es2panda_AstNode *typeAnnotation =
        g_impl->TSTypeAliasDeclarationTypeAnnotationConst(context, g_opaqueTypeAliasNode);
    es2panda_AstNode *mutableTypeAnnotation = const_cast<es2panda_AstNode *>(typeAnnotation);
    es2panda_AstNode *updatedTypeNode = g_impl->UpdateOpaqueTypeNode(context, mutableTypeAnnotation, doubleType);
    if (updatedTypeNode == nullptr)
        return false;
    g_impl->TSTypeAliasDeclarationSetTsTypeAnnotation(context, g_opaqueTypeAliasNode, updatedTypeNode);
    std::string bboTypeName = "BBOpaqueType";
    es2panda_Type *intType = g_impl->CreateIntType1(context, 1);
    es2panda_AstNode *bboTypeNode = g_impl->CreateOpaqueTypeNode(context, intType);
    es2panda_AstNode *bboTypeId = g_impl->CreateIdentifier1(context, const_cast<char *>(bboTypeName.c_str()));
    es2panda_AstNode *emptyTypeParameters = nullptr;
    es2panda_AstNode *bboTypeAlias =
        g_impl->CreateTSTypeAliasDeclaration(context, bboTypeId, emptyTypeParameters, bboTypeNode);
    if (bboTypeAlias == nullptr)
        return false;
    es2panda_Program *program = g_impl->ContextProgram(context);
    es2panda_AstNode *programAst = g_impl->ProgramAst(context, program);
    size_t statementLen = 0;
    es2panda_AstNode **statements = g_impl->BlockStatementStatementsConst(context, programAst, &statementLen);
    es2panda_AstNode **newStatements =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(context, statementLen + 1, sizeof(es2panda_AstNode *)));
    for (size_t i = 0; i < statementLen; i++) {
        newStatements[i] = statements[i];
    }
    newStatements[statementLen] = bboTypeAlias;
    g_impl->BlockStatementSetStatements(context, programAst, newStatements, statementLen + 1);
    g_impl->AstNodeSetParent(context, bboTypeAlias, programAst);
    es2panda_AstNode *createdNode1 = g_impl->CreateOpaqueTypeNode1(context);
    es2panda_AstNode *updatedNode1 = g_impl->UpdateOpaqueTypeNode1(context, createdNode1);
    g_impl->AstNodeSetParent(context, createdNode1, ast);
    g_impl->AstNodeSetParent(context, updatedNode1, ast);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    std::string astJsonStr = g_impl->AstNodeDumpEtsSrcConst(context, ast);
    if (!IsKeyInStr(astJsonStr, "type OpaqueType = double;") || !IsKeyInStr(astJsonStr, "type BBOpaqueType = int;")) {
        std::cerr << "Failed to update/add OpaqueType to AST: " << astJsonStr << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, OpaqueHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND