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
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 *   AllocMemory
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   BlockStatementSetStatements
 *   BlockStatementStatements
 *   ClassDeclarationDecoratorsConst
 *   ClassDeclarationDefinition
 *   ClassDeclarationDefinitionConst
 *   ClassDefinitionIdent
 *   ClassDefinitionIdentConst
 *   ClassDefinitionSetIdent
 *   ContextProgram
 *   CreateClassDeclaration
 *   CreateClassDefinition1
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   DestroyConfig
 *   IdentifierName
 *   IsClassDeclaration
 *   ProgramAst
 *   UpdateClassDeclaration
 */

static std::string source = R"(
class Animal {
    name: string;

    constructor(name: string) {
        this.name = name;
    }
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_animalClassDeclaration = nullptr;
es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindAnimalClassDeclaration(es2panda_AstNode *ast)
{
    if (!g_impl->IsClassDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindAnimalClassDeclaration);
        return;
    }

    g_animalClassDeclaration = ast;
}

/*
 *  Test ClassDeclaration CAPIS besides create and update
 */
static bool Check(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindAnimalClassDeclaration);
    if (!g_animalClassDeclaration) {
        std::cerr << "Fail to find animal class declaration." << std::endl;
        return false;
    }
    es2panda_AstNode *def = g_impl->ClassDeclarationDefinition(context, g_animalClassDeclaration);
    if (!def) {
        std::cerr << "Fail to get class declaration definition." << std::endl;
        return false;
    }
    const es2panda_AstNode *idConst = g_impl->ClassDefinitionIdentConst(context, def);
    if (strcmp(g_impl->IdentifierName(context, const_cast<es2panda_AstNode *>(idConst)), "Animal") != 0) {
        std::cerr << "Fail to get class declaration const name." << std::endl;
        return false;
    }
    es2panda_AstNode *id = g_impl->ClassDefinitionIdent(context, def);
    if (strcmp(g_impl->IdentifierName(context, id), "Animal") != 0) {
        std::cerr << "Fail to get class declaration name." << std::endl;
        return false;
    }

    const es2panda_AstNode *defConst = g_impl->ClassDeclarationDefinitionConst(context, g_animalClassDeclaration);
    if (!defConst) {
        std::cerr << "Fail to get const class declaration definition." << std::endl;
        return false;
    }
    es2panda_AstNode *id1 = g_impl->ClassDefinitionIdent(context, const_cast<es2panda_AstNode *>(defConst));
    if (strcmp(g_impl->IdentifierName(context, id1), "Animal") != 0) {
        std::cerr << "Fail to get class declaration name by defConst." << std::endl;
        return false;
    }
    size_t len = 0;
    es2panda_AstNode **decorators =
        g_impl->ClassDeclarationDecoratorsConst(context, const_cast<es2panda_AstNode *>(defConst), &len);
    if (decorators == nullptr) {
        std::cerr << "Fail to get decorators." << std::endl;
        return false;
    }
    if (len != 0) {
        std::cerr << "The number of decorator property should be zero at default." << std::endl;
        return false;
    }

    return true;
}

/*
 *   Test creating ClassDeclaration
 */
static bool TestCreateClassDeclaration(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    size_t sizeOfStatements = 0;
    auto *statements = g_impl->BlockStatementStatements(context, program, &sizeOfStatements);
    es2panda_AstNode **newStatements = static_cast<es2panda_AstNode **>(
        g_impl->AllocMemory(context, sizeOfStatements + 1, sizeof(es2panda_AstNode *)));
    for (size_t i = 0; i < sizeOfStatements; i++) {
        newStatements[i] = statements[i];
    }
    auto *identifier = g_impl->CreateIdentifier1(context, const_cast<char *>("Person"));
    auto *classDefinition = g_impl->CreateClassDefinition1(
        context, identifier, nullptr, 0, Es2pandaClassDefinitionModifiers::CLASS_DEFINITION_MODIFIERS_CLASS_DECL,
        Es2pandaModifierFlags::MODIFIER_FLAGS_FINAL);
    auto *classDeclaration = g_impl->CreateClassDeclaration(context, classDefinition);
    g_impl->AstNodeSetParent(context, classDefinition, classDeclaration);
    g_impl->AstNodeSetParent(context, identifier, classDefinition);
    newStatements[sizeOfStatements] = classDeclaration;
    g_impl->BlockStatementSetStatements(context, program, newStatements, sizeOfStatements + 1);
    g_impl->AstNodeSetParent(context, classDeclaration, program);
    std::string expectedStr("final class Person {}");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to create new class declaration." << std::endl;
        return false;
    }
    return true;
}

es2panda_AstNode *TransformUpdateClassDeclaration(es2panda_AstNode *ast)
{
    if (!g_impl->IsClassDeclaration(ast)) {
        return ast;
    }

    es2panda_AstNode *classdef = g_impl->ClassDeclarationDefinition(g_ctx, ast);
    es2panda_AstNode *defId = g_impl->ClassDefinitionIdent(g_ctx, classdef);
    if (strcmp(g_impl->IdentifierName(g_ctx, defId), "Person") != 0) {
        return ast;
    }
    g_impl->ClassDefinitionSetIdent(g_ctx, classdef, g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Bird")));
    es2panda_AstNode *updateClassDecl = g_impl->UpdateClassDeclaration(g_ctx, ast, classdef);
    if (updateClassDecl) {
        return updateClassDecl;
    }
    return ast;
}

/*
 *   Test updating classdeclaration
 *   Person -> Bird
 */
static bool TestUpdateClassDeclaration(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, TransformUpdateClassDeclaration,
                                                const_cast<char *>("transformupdateclassdeclaration"));

    std::string expectedStr("final class Bird {}");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update class declaration." << std::endl;
        return false;
    }

    return true;
}

/*
 *  Various testing entrances
 */
static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!Check(context, ast)) {
        return false;
    }

    if (!TestCreateClassDeclaration(context, ast)) {
        return false;
    }

    if (!TestUpdateClassDeclaration(context, ast)) {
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
        std::cerr << "Fail to execute on AfterParse phase" << std::endl;
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
