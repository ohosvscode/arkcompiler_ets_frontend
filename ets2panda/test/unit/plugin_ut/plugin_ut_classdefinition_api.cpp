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
 *   AstNodeScopeConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   ClassDefinitionAddToLocalVariableIsNeeded
 *   ClassDefinitionBody
 *   ClassDefinitionBodyConst
 *   ClassDefinitionCaptureVariable
 *   ClassDefinitionCapturedVariablesConst
 *   ClassDefinitionCtor
 *   ClassDefinitionEraseCapturedVariable
 *   ClassDefinitionHasComputedInstanceFieldConst
 *   ClassDefinitionHasMatchingPrivateKeyConst
 *   ClassDefinitionHasPrivateMethodConst
 *   ClassDefinitionIdent
 *   ClassDefinitionIdentConst
 *   ClassDefinitionImplements
 *   ClassDefinitionInternalNameConst
 *   ClassDefinitionIsAnonymousConst
 *   ClassDefinitionIsClassDefinitionCheckedConst
 *   ClassDefinitionIsExternConst
 *   ClassDefinitionIsFromExternalConst
 *   ClassDefinitionIsGlobalConst
 *   ClassDefinitionIsGlobalInitializedConst
 *   ClassDefinitionIsInnerConst
 *   ClassDefinitionIsLocalConst
 *   ClassDefinitionLocalIndexConst
 *   ClassDefinitionLocalPrefixConst
 *   ClassDefinitionLocalTypeCounter
 *   ClassDefinitionModifiersConst
 *   ClassDefinitionOrigEnumDeclConst
 *   ClassDefinitionSetAnonymousModifier
 *   ClassDefinitionSetCtor
 *   ClassDefinitionSetGlobalInitialized
 *   ClassDefinitionSetIdent
 *   ClassDefinitionSetInnerModifier
 *   ClassDefinitionSetInternalName
 *   ClassDefinitionSetModifiers
 *   ClassDefinitionSetOrigEnumDecl
 *   ClassDefinitionSetScope
 *   ClassDefinitionSetSuper
 *   ClassDefinitionSetTypeParams
 *   ClassDefinitionSuper
 *   ClassDefinitionSuperConst
 *   ClassDefinitionSuperTypeParams
 *   ClassDefinitionSuperTypeParamsConst
 *   ClassDefinitionTypeParams
 *   ClassDefinitionTypeParamsConst
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   DestroyConfig
 *   IsClassDefinition
 *   UpdateClassDefinition
 *   UpdateClassDefinition2
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *classDefinition = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
class MyClass {
    public x: number;

    constructor() {
        this.x = 0;

    }
}
)");

static void FindClassDefinition(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        classDefinition = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindClassDefinition);
}

/*
 *    TestTransformUpdateClassDefinition
 */
es2panda_AstNode *TransformUpdateClassDefinition(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        es2panda_AstNode *Ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdateIdent"));

        size_t bodyLen = 0;
        es2panda_AstNode **oldBody = g_impl->ClassDefinitionBody(g_ctx, ast, &bodyLen);
        size_t implementsLen = 0;
        es2panda_AstNode **implements = g_impl->ClassDefinitionImplements(g_ctx, ast, &implementsLen);
        auto modifiers = g_impl->ClassDefinitionModifiersConst(g_ctx, ast);
        es2panda_AstNode *superTypeParams = g_impl->ClassDefinitionSuperTypeParams(g_ctx, ast);

        es2panda_AstNode *newnode =
            g_impl->UpdateClassDefinition(g_ctx, ast, nullptr, nullptr, superTypeParams, implements, implementsLen,
                                          nullptr, nullptr, oldBody, bodyLen, modifiers, MODIFIER_FLAGS_NONE);

        g_impl->ClassDefinitionSetIdent(g_ctx, newnode, Ident);
        if (auto scope = g_impl->AstNodeScopeConst(g_ctx, ast)) {
            g_impl->ClassDefinitionSetScope(g_ctx, newnode, scope);
        }
        g_impl->AstNodeSetParent(g_ctx, Ident, newnode);
        if (superTypeParams) {
            g_impl->AstNodeSetParent(g_ctx, superTypeParams, newnode);
        }
        for (size_t i = 0; i < implementsLen; ++i) {
            if (implements[i]) {
                g_impl->AstNodeSetParent(g_ctx, implements[i], newnode);
            }
        }
        for (size_t i = 0; i < bodyLen; ++i) {
            if (oldBody[i]) {
                g_impl->AstNodeSetParent(g_ctx, oldBody[i], newnode);
            }
        }

        es2panda_AstNode *typeParams = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("TypeParams"));
        g_impl->ClassDefinitionSetTypeParams(g_ctx, ast, typeParams);
        return newnode;
    }
    return ast;
}

/*
 *    TestTransformUpdateClassDefinition2
 */
es2panda_AstNode *TransformUpdateClassDefinition2(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        es2panda_AstNode *Ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdateIdent2"));
        auto modifiers = g_impl->ClassDefinitionModifiersConst(g_ctx, ast);

        es2panda_AstNode *newnode = g_impl->UpdateClassDefinition2(g_ctx, ast, nullptr, modifiers, MODIFIER_FLAGS_NONE);

        g_impl->ClassDefinitionSetIdent(g_ctx, newnode, Ident);
        if (auto scope = g_impl->AstNodeScopeConst(g_ctx, ast)) {
            g_impl->ClassDefinitionSetScope(g_ctx, newnode, scope);
        }

        return newnode;
    }
    return ast;
}

/*
 *    TestClassDefinition Api
 */
static bool TestClassDefinition(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *ident = g_impl->ClassDefinitionIdent(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(ident)), "UpdateIdent") == 0)) {
        return false;
    }

    const es2panda_AstNode *identConst = g_impl->ClassDefinitionIdentConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(identConst)), "UpdateIdent") ==
          0)) {
        return false;
    }

    char *internalName = const_cast<char *>("namelost");
    g_impl->ClassDefinitionSetInternalName(context, ast, internalName);
    const char *privateId = g_impl->ClassDefinitionInternalNameConst(context, ast);
    if (privateId == internalName) {
        return false;
    }

    es2panda_AstNode *superClass = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("CreateIdent"));

    g_impl->ClassDefinitionSetSuper(context, ast, superClass);

    es2panda_AstNode *super = g_impl->ClassDefinitionSuper(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(super)), "CreateIdent") == 0)) {
        return false;
    }

    const es2panda_AstNode *superConst = g_impl->ClassDefinitionSuperConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(superConst)), "CreateIdent") ==
          0)) {
        return false;
    }

    return true;
}

/*
 *    TestClassDefinitionBool Api
 */
static bool TestClassDefinitionBool(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (g_impl->ClassDefinitionIsGlobalConst(context, ast)) {
        return false;
    }

    if (g_impl->ClassDefinitionIsLocalConst(context, ast)) {
        return false;
    }

    if (g_impl->ClassDefinitionIsExternConst(context, ast)) {
        return false;
    }

    if (g_impl->ClassDefinitionIsFromExternalConst(context, ast)) {
        return false;
    }

    if (g_impl->ClassDefinitionIsInnerConst(context, ast)) {
        return false;
    }

    if (g_impl->ClassDefinitionIsGlobalInitializedConst(context, ast)) {
        return false;
    }

    if (g_impl->ClassDefinitionIsClassDefinitionCheckedConst(context, ast)) {
        return false;
    }

    if (g_impl->ClassDefinitionIsAnonymousConst(context, ast)) {
        return false;
    }

    return true;
}

/*
 *    TestClassDefinition1
 */
static bool TestClassDefinition1(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->ClassDefinitionSetGlobalInitialized(context, ast);
    g_impl->ClassDefinitionSetInnerModifier(context, ast);
    g_impl->ClassDefinitionSetAnonymousModifier(context, ast);
    Es2pandaClassDefinitionModifiers modifiers = g_impl->ClassDefinitionModifiersConst(context, ast);
    if (modifiers == 0) {
        return false;
    }
    g_impl->ClassDefinitionSetModifiers(context, ast, modifiers);
    size_t bodyLen = 0;
    es2panda_AstNode **oldBody = g_impl->ClassDefinitionBodyConst(g_ctx, ast, &bodyLen);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, oldBody[0]), "public x: number;") == 0) {
        return false;
    }
    es2panda_AstNode *ctor = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Ctor"));
    g_impl->ClassDefinitionSetCtor(g_ctx, ast, ctor);
    es2panda_AstNode *ctor1 = g_impl->ClassDefinitionCtor(g_ctx, ast);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, ctor1), "Ctor") != 0) {
        return false;
    }

    es2panda_AstNode *typeParams1 = g_impl->ClassDefinitionTypeParams(g_ctx, ast);
    if (typeParams1 != nullptr) {
        std::cerr << "Fail to find TypeParams" << std::endl;
        return false;
    }

    const es2panda_AstNode *typeParams1const = g_impl->ClassDefinitionTypeParamsConst(g_ctx, ast);
    if (typeParams1const != nullptr) {
        std::cerr << "Fail to find TypeParams" << std::endl;
        return false;
    }
    es2panda_AstNode *SuperTypeParams = g_impl->ClassDefinitionSuperTypeParams(g_ctx, ast);
    if (SuperTypeParams != nullptr) {
        std::cerr << "Fail to find SuperTypeParams" << std::endl;
        return false;
    }

    const es2panda_AstNode *SuperTypeParamsConst = g_impl->ClassDefinitionSuperTypeParamsConst(g_ctx, ast);
    if (SuperTypeParamsConst != nullptr) {
        std::cerr << "Fail to find SuperTypeParamsConst" << std::endl;
        return false;
    }

    return true;
}

/*
 *    TestClassDefinition2
 */
static bool TestClassDefinition2(es2panda_Context *context, es2panda_AstNode *ast)
{
    size_t bodyLen = 0;
    int implements = g_impl->ClassDefinitionLocalTypeCounter(g_ctx, ast);
    if (implements == 0) {
        std::cerr << "Fail to find implements" << std::endl;
        return false;
    }
    int implements1 = g_impl->ClassDefinitionLocalIndexConst(g_ctx, ast);
    if (implements1 == 0) {
        std::cerr << "Fail to find implements1" << std::endl;
        return false;
    }

    const char *str = g_impl->ClassDefinitionLocalPrefixConst(g_ctx, ast);
    if (str == nullptr) {
        std::cerr << "Fail to find str" << std::endl;
        return false;
    }

    es2panda_Variable **vars = g_impl->ClassDefinitionCapturedVariablesConst(g_ctx, ast, &bodyLen);
    if (vars == nullptr) {
        std::cerr << "Fail to find vars" << std::endl;
        return false;
    }

    es2panda_AstNode *enumDecl = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("EnumDecl"));
    g_impl->ClassDefinitionSetOrigEnumDecl(g_ctx, ast, enumDecl);
    es2panda_AstNode *enumDecl1 = g_impl->ClassDefinitionOrigEnumDeclConst(g_ctx, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, enumDecl1), "EnumDecl") == 0)) {
        std::cerr << "Fail to find EnumDecl" << std::endl;
        return false;
    }

    return true;
}

/*
 *     TestClassDefinitionBool1
 */
static bool TestClassDefinitionBool1(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_Variable *var = nullptr;
    if (!g_impl->ClassDefinitionCaptureVariable(context, ast, var)) {
        return false;
    }

    if (!g_impl->ClassDefinitionAddToLocalVariableIsNeeded(context, ast, var)) {
        return false;
    }

    if (!g_impl->ClassDefinitionEraseCapturedVariable(context, ast, var)) {
        return false;
    }

    if (g_impl->ClassDefinitionHasPrivateMethodConst(context, ast)) {
        return false;
    }

    if (g_impl->ClassDefinitionHasComputedInstanceFieldConst(context, ast)) {
        return false;
    }

    char *name = const_cast<char *>("namelo");
    if (g_impl->ClassDefinitionHasMatchingPrivateKeyConst(context, ast, name)) {
        return false;
    }

    return true;
}

static bool TemplateElementHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindClassDefinition);
    if (classDefinition == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateClassDefinition,
                                                const_cast<char *>("TransformCreateClassProperty"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("UpdateIdent") == std::string::npos) {
        std::cerr << "Fail to find UpdateIdent" << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindClassDefinition);
    if (!TestClassDefinition(context, classDefinition)) {
        return false;
    }

    if (!TestClassDefinitionBool(context, classDefinition)) {
        return false;
    }

    if (!TestClassDefinitionBool1(context, classDefinition)) {
        return false;
    }

    if (!TestClassDefinition1(context, classDefinition)) {
        return false;
    }

    if (!TestClassDefinition2(context, classDefinition)) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateClassDefinition2,
                                                const_cast<char *>("TransformUpdateClassDefinition2"));
    std::string str6(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str6.find("UpdateIdent2") == std::string::npos) {
        std::cerr << "Fail to find UpdateIdent" << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, TemplateElementHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND