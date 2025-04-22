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
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSReExportDeclaration
 *   CreateIdentifier1
 *   CreateNumberLiteral1
 *   CreateTSEnumMember
 *   CreateTSEnumMember1
 *   DestroyConfig
 *   ETSReExportDeclarationGetETSImportDeclarations
 *   ETSReExportDeclarationGetETSImportDeclarationsConst
 *   ETSReExportDeclarationGetProgramPathConst
 *   ETSReExportDeclarationGetUserPathsConst
 *   IsETSReExportDeclaration
 *   IsTSEnumMember
 *   TSEnumMemberInit
 *   TSEnumMemberInitConst
 *   TSEnumMemberIsGeneratedConst
 *   TSEnumMemberKey
 *   TSEnumMemberKeyConst
 *   UpdateETSReExportDeclaration
 *   UpdateTSEnumMember
 *   UpdateTSEnumMember1
 */

static std::string source = R"(
    enum E { X = 1 };
    export {Test1} from "./key";
    let values: (string|Int|null)[];
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *enumMember = nullptr;
static es2panda_AstNode *reExportDecl = nullptr;
static es2panda_AstNode *packageDecl = nullptr;
static es2panda_AstNode *unionType = nullptr;

static void FindTSEnumMember(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSEnumMember(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSEnumMember);
        return;
    }
    enumMember = ast;
}

static void FindETSReExportDeclaration(es2panda_AstNode *ast)
{
    if (!g_impl->IsETSReExportDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindETSReExportDeclaration);
        return;
    }
    reExportDecl = ast;
}

static void FindETSPackageDeclaration(es2panda_AstNode *ast)
{
    if (!g_impl->IsETSPackageDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindETSPackageDeclaration);
        return;
    }
    packageDecl = ast;
}

static void FindETSUnionType(es2panda_AstNode *ast)
{
    if (!g_impl->IsETSUnionType(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindETSUnionType);
        return;
    }
    unionType = ast;
}

es2panda_AstNode *TraverseTSEnumMemberCreate(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumMember(ast)) {
        es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Y"));
        es2panda_AstNode *init = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *newEnumMember = g_impl->CreateTSEnumMember(g_ctx, key, init);
        g_impl->AstNodeSetParent(g_ctx, key, newEnumMember);
        g_impl->AstNodeSetParent(g_ctx, init, newEnumMember);
        return newEnumMember;
    }
    return ast;
}

es2panda_AstNode *TraverseTSEnumMemberUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumMember(ast)) {
        es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Z"));
        es2panda_AstNode *init = g_impl->CreateNumberLiteral1(g_ctx, 3);
        es2panda_AstNode *updateEnumMember = g_impl->UpdateTSEnumMember(g_ctx, ast, key, init);
        g_impl->AstNodeSetParent(g_ctx, key, updateEnumMember);
        g_impl->AstNodeSetParent(g_ctx, init, updateEnumMember);
        return updateEnumMember;
    }
    return ast;
}

es2panda_AstNode *TraverseTSEnumMemberCreate1(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumMember(ast)) {
        es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Y"));
        es2panda_AstNode *init = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *newEnumMember = g_impl->CreateTSEnumMember1(g_ctx, key, init, true);
        g_impl->AstNodeSetParent(g_ctx, key, newEnumMember);
        g_impl->AstNodeSetParent(g_ctx, init, newEnumMember);
        return newEnumMember;
    }
    return ast;
}

es2panda_AstNode *TraverseTSEnumMemberUpdate1(es2panda_AstNode *ast)
{
    if (g_impl->IsTSEnumMember(ast)) {
        es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Z"));
        es2panda_AstNode *init = g_impl->CreateNumberLiteral1(g_ctx, 3);
        es2panda_AstNode *updateEnumMember = g_impl->UpdateTSEnumMember1(g_ctx, ast, key, init, true);
        g_impl->AstNodeSetParent(g_ctx, key, updateEnumMember);
        g_impl->AstNodeSetParent(g_ctx, init, updateEnumMember);
        return updateEnumMember;
    }
    return ast;
}

es2panda_AstNode *TraverseETSReExportDeclarationCreate(es2panda_AstNode *ast)
{
    if (g_impl->IsETSReExportDeclaration(ast)) {
        es2panda_AstNode *importDecl = g_impl->ETSReExportDeclarationGetETSImportDeclarations(g_ctx, reExportDecl);
        char *userPaths[] = {const_cast<char *>("./key.ets")};
        es2panda_AstNode *exportDecl =
            g_impl->CreateETSReExportDeclaration(g_ctx, importDecl, userPaths, 1, const_cast<char *>("./key.ets"));
        g_impl->AstNodeSetParent(g_ctx, importDecl, exportDecl);
        return exportDecl;
    }
    return ast;
}

es2panda_AstNode *TraverseETSReExportDeclarationUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsETSReExportDeclaration(ast)) {
        es2panda_AstNode *import = g_impl->ETSReExportDeclarationGetETSImportDeclarations(g_ctx, reExportDecl);
        char *userPaths[] = {const_cast<char *>("./key.ets")};
        es2panda_AstNode *exportDecl =
            g_impl->UpdateETSReExportDeclaration(g_ctx, ast, import, userPaths, 1, const_cast<char *>("./key.ets"));
        g_impl->AstNodeSetParent(g_ctx, import, exportDecl);
        return exportDecl;
    }
    return ast;
}

es2panda_AstNode *TraverseETSPackageDeclarationUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsETSPackageDeclaration(ast)) {
        es2panda_AstNode *name = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("world"));
        es2panda_AstNode *newPackageDeclaration = g_impl->UpdateETSPackageDeclaration(g_ctx, ast, name);
        g_impl->AstNodeSetParent(g_ctx, name, newPackageDeclaration);
        return newPackageDeclaration;
    }
    return ast;
}

es2panda_AstNode *TraverseETSUnionTypeCreate(es2panda_AstNode *ast)
{
    if (g_impl->IsETSUnionType(ast)) {
        es2panda_AstNode *arg1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, arg1);
        es2panda_AstNode *typeReference1 = g_impl->CreateETSTypeReference(g_ctx, part1);
        es2panda_AstNode *arg2 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *part2 = g_impl->CreateETSTypeReferencePart1(g_ctx, arg2);
        es2panda_AstNode *typeReference2 = g_impl->CreateETSTypeReference(g_ctx, part2);
        es2panda_AstNode *types[2] = {typeReference1, typeReference2};
        es2panda_AstNode *newUnionType = g_impl->CreateETSUnionTypeIr(g_ctx, types, 2);
        g_impl->AstNodeSetParent(g_ctx, typeReference1, newUnionType);
        g_impl->AstNodeSetParent(g_ctx, typeReference2, newUnionType);
        return newUnionType;
    }
    return ast;
}

es2panda_AstNode *TraverseETSUnionTypeUpdate(es2panda_AstNode *ast)
{
    if (g_impl->IsETSUnionType(ast)) {
        es2panda_AstNode *arg1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, arg1);
        es2panda_AstNode *typeReference1 = g_impl->CreateETSTypeReference(g_ctx, part1);
        es2panda_AstNode *arg2 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part2 = g_impl->CreateETSTypeReferencePart1(g_ctx, arg2);
        es2panda_AstNode *typeReference2 = g_impl->CreateETSTypeReference(g_ctx, part2);
        es2panda_AstNode *types[2] = {typeReference1, typeReference2};
        es2panda_AstNode *updateUnionType = g_impl->UpdateETSUnionTypeIr(g_ctx, ast, types, 2);
        g_impl->AstNodeSetParent(g_ctx, typeReference1, updateUnionType);
        g_impl->AstNodeSetParent(g_ctx, typeReference2, updateUnionType);
        return updateUnionType;
    }
    return ast;
}

static bool GetTSEnumMemberValue(es2panda_Context *context)
{
    es2panda_AstNode *key = g_impl->TSEnumMemberKey(context, enumMember);
    const es2panda_AstNode *keyConst = g_impl->TSEnumMemberKeyConst(context, enumMember);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, key), "Z") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(keyConst)), "Z") == 0)) {
        return false;
    }
    es2panda_AstNode *init = g_impl->TSEnumMemberInit(context, enumMember);
    const es2panda_AstNode *initConst = g_impl->TSEnumMemberInitConst(context, enumMember);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, init), "3") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(initConst)), "3") == 0)) {
        return false;
    }
    if (!g_impl->TSEnumMemberIsGeneratedConst(context, enumMember)) {
        return false;
    }
    return true;
}

/*
 *  Test the create and update of TS enum member.
 *  Create TS enum member with Y = 2
 *  Update TS enum member is changed to Z = 3
 */
static bool TSEnumMemberHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSEnumMember);
    if (enumMember == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseTSEnumMemberCreate,
                                                const_cast<char *>("TraverseTSEnumMemberCreate"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("Y = 2") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseTSEnumMemberUpdate,
                                                const_cast<char *>("TraverseTSEnumMemberUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("Z = 3") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseTSEnumMemberCreate1,
                                                const_cast<char *>("TraverseTSEnumMemberCreate1"));
    std::string create1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1.find("Y = 2") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseTSEnumMemberUpdate1,
                                                const_cast<char *>("TraverseTSEnumMemberUpdate1"));
    std::string update1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update1.find("Z = 3") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindTSEnumMember);
    if (!GetTSEnumMemberValue(context)) {
        return false;
    }
    return true;
}

/*
 *  Test the ETS re-export declaration API.
 */
static bool ETSReExportDeclarationHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSReExportDeclaration);
    if (reExportDecl == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseETSReExportDeclarationCreate,
                                                const_cast<char *>("TraverseETSReExportDeclarationCreate"));
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseETSReExportDeclarationUpdate,
                                                const_cast<char *>("TraverseETSReExportDeclarationUpdate"));
    g_impl->AstNodeIterateConst(context, ast, FindETSReExportDeclaration);
    es2panda_AstNode *importDecl1 = g_impl->ETSReExportDeclarationGetETSImportDeclarationsConst(context, reExportDecl);
    es2panda_AstNode *importDecl2 = g_impl->ETSReExportDeclarationGetETSImportDeclarations(context, reExportDecl);
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, importDecl1));
    if (str1.find("Test1 as Test1") == std::string::npos) {
        return false;
    }
    std::string str2(g_impl->AstNodeDumpEtsSrcConst(context, importDecl2));
    if (str2.find("Test1 as Test1") == std::string::npos) {
        return false;
    }
    size_t returnTypeLen = 0;
    char **userPaths = g_impl->ETSReExportDeclarationGetUserPathsConst(context, reExportDecl, &returnTypeLen);
    if (!(strcmp(userPaths[0], "./key.ets") == 0)) {
        return false;
    }
    const char *programPath = g_impl->ETSReExportDeclarationGetProgramPathConst(context, reExportDecl);
    if (!(strcmp(programPath, "./key.ets") == 0)) {
        return false;
    }
    return true;
}

/*
 *  Test the create and update of ETS package declaration.
 *  Create ETS package declaration with name "hello"
 *  Update ETS package declaration is changed to name "world"
 */
static bool ETSPackageDeclarationHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *name = g_impl->CreateIdentifier1(context, const_cast<char *>("hello"));
    es2panda_AstNode *packageDeclaration = g_impl->CreateETSPackageDeclaration(context, name);
    g_impl->AstNodeSetParent(context, name, packageDeclaration);
    AppendStatementToProgram(context, ast, packageDeclaration);
    g_impl->AstNodeIterateConst(context, ast, FindETSPackageDeclaration);
    if (packageDecl == nullptr) {
        return false;
    }
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("package hello;") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseETSPackageDeclarationUpdate,
                                                const_cast<char *>("TraverseETSPackageDeclarationUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("package world;") == std::string::npos) {
        return false;
    }
    return true;
}

/*
 *  Test the create and update of ETS union type.
 *  Create ETS union type with (number | string)
 *  Update ETS union type is changed to (string | number)
 */
static bool ETSUnionTypeHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSUnionType);
    if (unionType == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseETSUnionTypeCreate,
                                                const_cast<char *>("TraverseETSUnionTypeCreate"));
    std::string create(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create.find("(number | string)") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindETSUnionType);
    size_t returnTypeLen = 0;
    es2panda_AstNode **types = g_impl->ETSUnionTypeIrTypesConst(context, unionType, &returnTypeLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, types[0]), "number") == 0) ||
        !(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, types[1]), "string") == 0)) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, TraverseETSUnionTypeUpdate,
                                                const_cast<char *>("TraverseETSUnionTypeUpdate"));
    std::string update(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update.find("(string | number)") == std::string::npos) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!TSEnumMemberHandle(context, ast)) {
        return false;
    }
    if (!ETSReExportDeclarationHandle(context, ast)) {
        return false;
    }
    if (!ETSPackageDeclarationHandle(context, ast)) {
        return false;
    }
    if (!ETSUnionTypeHandle(context, ast)) {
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
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
