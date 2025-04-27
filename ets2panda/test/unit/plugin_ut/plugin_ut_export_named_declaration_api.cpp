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
#include <cstring>
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/* *
 * Covered C API List:
 * AstNodeDumpJSONConst
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeSetParent
 * AstNodeTransformChildrenRecursively
 * CreateConfig
 * CreateContextFromString
 * CreateIdentifier1
 * CreateNumberLiteral1
 * CreateStringLiteral1
 * CreateExportSpecifier
 * CreateExportNamedDeclaration
 * CreateExportNamedDeclaration1
 * CreateExportNamedDeclaration2
 * CreateVariableDeclarator1
 * CreateVariableDeclaration
 * DestroyConfig
 * IsExportNamedDeclaration
 * ExportNamedDeclarationSourceConst
 * ExportNamedDeclarationSpecifiersConst
 * ExportNamedDeclarationDeclConst
 * AllocMemory
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_exportNamedDeclaration = nullptr;

static auto g_source = std::string(R"(
    let existVar = 1;
    export { existVar };
)");

static void FindExportNamedDeclarationLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsExportNamedDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindExportNamedDeclarationLet);
        return;
    }
    g_exportNamedDeclaration = ast;
}

/*
 * Test the CreateExportNamedDeclaration scene contents
 */
es2panda_AstNode *CreateExportNamedDeclarationHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsExportNamedDeclaration(ast)) {
        es2panda_AstNode *localIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newExistVar"));
        es2panda_AstNode *exportedIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("existVar"));
        es2panda_AstNode *exportSpecifier = g_impl->CreateExportSpecifier(g_ctx, localIdent, exportedIdent);
        auto **properties = static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        properties[0] = exportSpecifier;

        es2panda_AstNode *sourceNamedDecl =
            g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("./named_declaration.ets"));
        es2panda_AstNode *exportExportNamed =
            g_impl->CreateExportNamedDeclaration(g_ctx, sourceNamedDecl, properties, 1);
        g_impl->AstNodeSetParent(g_ctx, localIdent, exportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, exportedIdent, exportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, exportSpecifier, exportExportNamed);
        return exportExportNamed;
    }
    return ast;
}

/*
 * Test the UpdateExportNamedDeclaration scene contents
 */
es2panda_AstNode *UpdateExportNamedDeclarationHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsExportNamedDeclaration(ast)) {
        es2panda_AstNode *localIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateExistVar"));
        es2panda_AstNode *exportedIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("existVar"));
        es2panda_AstNode *exportSpecifier = g_impl->CreateExportSpecifier(g_ctx, localIdent, exportedIdent);
        auto **properties = static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        properties[0] = exportSpecifier;

        es2panda_AstNode *sourceNamedDecl =
            g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("./named_declaration.ets"));
        es2panda_AstNode *exportExportNamed =
            g_impl->UpdateExportNamedDeclaration(g_ctx, ast, sourceNamedDecl, properties, 1);
        g_impl->AstNodeSetParent(g_ctx, localIdent, exportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, exportedIdent, exportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, exportSpecifier, exportExportNamed);
        return exportExportNamed;
    }
    return ast;
}

/*
 * Test the CreateExportNamedDeclaration1 scene contents
 */
es2panda_AstNode *CreateExportNamedDeclaration1Handle(es2panda_AstNode *ast)
{
    if (g_impl->IsExportNamedDeclaration(ast)) {
        es2panda_AstNode *localIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newExistVar1"));
        es2panda_AstNode *exportedIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("existVar"));
        es2panda_AstNode *exportSpecifier = g_impl->CreateExportSpecifier(g_ctx, localIdent, exportedIdent);
        auto **properties = static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        properties[0] = exportSpecifier;

        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral1(g_ctx, 1);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);

        auto declaration = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, declaration);

        es2panda_AstNode *exportExportNamed = g_impl->CreateExportNamedDeclaration1(g_ctx, nullptr, properties, 1);

        g_impl->AstNodeSetParent(g_ctx, localIdent, exportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, exportedIdent, exportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, declaration, exportExportNamed);
        g_impl->AstNodeSetParent(g_ctx, exportSpecifier, exportExportNamed);
        return exportExportNamed;
    }
    return ast;
}

/*
 * Test the UpdateExportNamedDeclaration1 scene contents
 */
es2panda_AstNode *UpdateExportNamedDeclaration1Handle(es2panda_AstNode *ast)
{
    if (g_impl->IsExportNamedDeclaration(ast)) {
        es2panda_AstNode *localIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateExistVar1"));
        es2panda_AstNode *exportedIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("existVar"));
        es2panda_AstNode *exportSpecifier = g_impl->CreateExportSpecifier(g_ctx, localIdent, exportedIdent);
        auto **properties = static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        properties[0] = exportSpecifier;

        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("b"));
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral1(g_ctx, 1);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);

        auto declaration = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, declaration);

        es2panda_AstNode *exportExportNamed = g_impl->UpdateExportNamedDeclaration1(g_ctx, ast, nullptr, properties, 1);

        g_impl->AstNodeSetParent(g_ctx, localIdent, exportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, exportedIdent, exportSpecifier);
        g_impl->AstNodeSetParent(g_ctx, declaration, exportExportNamed);
        g_impl->AstNodeSetParent(g_ctx, exportSpecifier, exportExportNamed);
        return exportExportNamed;
    }
    return ast;
}

/*
 * Test the CreateExportNamedDeclaration2 scene contents
 */
es2panda_AstNode *CreateExportNamedDeclaration2Handle(es2panda_AstNode *ast)
{
    if (g_impl->IsExportNamedDeclaration(ast)) {
        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newExistVar2"));
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral1(g_ctx, 1);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);

        auto declaration = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, declaration);

        es2panda_AstNode *exportExportNamed = g_impl->CreateExportNamedDeclaration2(g_ctx, declaration);

        g_impl->AstNodeSetParent(g_ctx, declaration, exportExportNamed);
        return exportExportNamed;
    }
    return ast;
}

/*
 * Test the UpdateExportNamedDeclaration2 scene contents
 */
es2panda_AstNode *UpdateExportNamedDeclaration2Handle(es2panda_AstNode *ast)
{
    if (g_impl->IsExportNamedDeclaration(ast)) {
        es2panda_AstNode *varIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateExistVar2"));
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral1(g_ctx, 1);
        auto declarator = g_impl->CreateVariableDeclarator1(
            g_ctx, Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET, varIdent, numberLiteral);

        auto declaration = g_impl->CreateVariableDeclaration(
            g_ctx, Es2pandaVariableDeclarationKind::VARIABLE_DECLARATION_KIND_LET, &declarator, 1);
        g_impl->AstNodeSetParent(g_ctx, varIdent, declarator);
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, declarator);
        g_impl->AstNodeSetParent(g_ctx, declarator, declaration);

        es2panda_AstNode *exportExportNamed = g_impl->UpdateExportNamedDeclaration2(g_ctx, ast, declaration);

        g_impl->AstNodeSetParent(g_ctx, declaration, exportExportNamed);
        return exportExportNamed;
    }
    return ast;
}

/*
 * Test the content of the StatsExportNamedDeclaration scene property
 */
static bool StatsExportNamedDeclarationHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateExportNamedDeclarationHandle,
                                                const_cast<char *>("CreateExportNamedDeclarationHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindExportNamedDeclarationLet);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("export { existVar as newExistVar }") == std::string::npos) {
        std::cout << "Fail to find create namedDeclaration value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateExportNamedDeclarationHandle,
                                                const_cast<char *>("UpdateExportNamedDeclarationHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindExportNamedDeclarationLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("export { existVar as updateExistVar }") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    const es2panda_AstNode *sourceConst = g_impl->ExportNamedDeclarationSourceConst(context, g_exportNamedDeclaration);
    std::string sourceStr(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(sourceConst)));
    if (sourceStr.find("./named_declaration.ets") == std::string::npos) {
        std::cout << "Fail to find sourceConst value." << std::endl;
        return false;
    }

    size_t len = 1;
    es2panda_AstNode **specifiersConst =
        g_impl->ExportNamedDeclarationSpecifiersConst(context, g_exportNamedDeclaration, &len);
    std::string specifiersStr(g_impl->AstNodeDumpEtsSrcConst(context, *specifiersConst));
    if (specifiersStr.find("existVar as updateExistVar") == std::string::npos) {
        std::cout << "Fail to find specifiersConst value." << std::endl;
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateExportNamedDeclaration1Handle,
                                                const_cast<char *>("CreateExportNamedDeclaration1Handle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindExportNamedDeclarationLet);
    std::string create1Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1Str.find("export { existVar as newExistVar1 }") == std::string::npos) {
        std::cout << "Fail to find create1 namedDeclaration value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateExportNamedDeclaration1Handle,
                                                const_cast<char *>("UpdateExportNamedDeclaration1Handle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindExportNamedDeclarationLet);
    std::string update1Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update1Str.find("export { existVar as updateExistVar1 }") == std::string::npos) {
        std::cout << "Fail to find update1 expression value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateExportNamedDeclaration2Handle,
                                                const_cast<char *>("CreateExportNamedDeclaration2Handle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindExportNamedDeclarationLet);
    std::string create2Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create2Str.find("export {  }") == std::string::npos) {
        std::cout << "Fail to find create2 namedDeclaration value." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateExportNamedDeclaration2Handle,
                                                const_cast<char *>("UpdateExportNamedDeclaration2Handle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindExportNamedDeclarationLet);
    std::string update2Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update2Str.find("export {  }") == std::string::npos) {
        std::cout << "Fail to find update2 expression value." << std::endl;
        return false;
    }

    const es2panda_AstNode *declConst = g_impl->ExportNamedDeclarationDeclConst(context, g_exportNamedDeclaration);
    std::string declStr(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(declConst)));
    if (declStr.find("let updateExistVar2 = 1") == std::string::npos) {
        std::cout << "Fail to find declConst value." << std::endl;
        return false;
    }

    return StatsExportNamedDeclarationHandle(context, ast);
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
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND