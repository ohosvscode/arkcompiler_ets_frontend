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
 *   AllocMemory
 *   AstNodeClearScope
 *   AstNodeDumpJSONConst
 *   AstNodeHasExportAliasConst
 *   AstNodeIsAnyChildConst
 *   AstNodeIsDeclareConst
 *   AstNodeIsDefaultExportedConst
 *   AstNodeIsDefiniteConst
 *   AstNodeIsExportedTypeConst
 *   AstNodeIsInConst
 *   AstNodeIsInternalConst
 *   AstNodeIsNativeConst
 *   AstNodeIsOutConst
 *   AstNodeIsScopeBearerConst
 *   AstNodeIsSetterConst
 *   AstNodeIsSynchronizedConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildren
 *   AstNodeTransformChildrenRecursively
 *   AstNodeTransformChildrenRecursivelyPostorder
 *   AstNodeTransformChildrenRecursivelyPreorder
 *   ClassDefinitionCtorConst
 *   ClassDefinitionModifiersConst
 *   CreateClassDefinition
 *   CreateClassDefinition2
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSNewClassInstanceExpression
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   DestroyConfig
 *   IsClassDefinition
 *   IsETSNewClassInstanceExpression
 *   IsMethodDefinition
 *   MethodDefinitionKindConst
 *   UpdateClassDefinition1
 *   UpdateETSNewClassInstanceExpression1
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *classDefinition = nullptr;
static auto source = std::string(R"(
class MyClass {
}

function main() { let a = 5;}
)");

static void FindClassDefinition(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        classDefinition = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindClassDefinition);
}

es2panda_AstNode *TransformUpdateETSNewClassInstanceExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewClassInstanceExpression(ast)) {
        es2panda_AstNode *new_value = g_impl->CreateNumberLiteral(g_ctx, 4);
        es2panda_AstNode **new_args =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        new_args[0] = new_value;

        es2panda_AstNode *new_type_id = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("A"));
        es2panda_AstNode *new_type_part = g_impl->CreateETSTypeReferencePart(g_ctx, new_type_id, nullptr, nullptr);
        es2panda_AstNode *new_type_ref = g_impl->CreateETSTypeReference(g_ctx, new_type_part);

        es2panda_AstNode *other_instance =
            g_impl->CreateETSNewClassInstanceExpression(g_ctx, new_type_ref, new_args, 1);

        g_impl->AstNodeSetParent(g_ctx, new_type_id, new_type_part);
        g_impl->AstNodeSetParent(g_ctx, new_type_part, new_type_ref);
        g_impl->AstNodeSetParent(g_ctx, new_value, other_instance);
        g_impl->AstNodeSetParent(g_ctx, new_type_ref, other_instance);

        es2panda_AstNode *updated_instance = g_impl->UpdateETSNewClassInstanceExpression1(g_ctx, ast, other_instance);

        return updated_instance;
    }
    return ast;
}

/*
 *    Test CreateClassDefinition Api
 *    "class MyClass { }"
 *    is changed to
 *    "class CreateIdent { }"
 */
es2panda_AstNode *TransformCreateClassDefinition(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        es2panda_AstNode *Ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("CreateIdent"));
        auto modifiers = g_impl->ClassDefinitionModifiersConst(g_ctx, ast);
        es2panda_AstNode *newnode = g_impl->CreateClassDefinition(g_ctx, Ident, nullptr, nullptr, nullptr, 0, nullptr,
                                                                  0, nullptr, 0, modifiers, MODIFIER_FLAGS_NONE);
        g_impl->AstNodeSetParent(g_ctx, Ident, newnode);
        return newnode;
    }
    return ast;
}

/*
 *    Test UpdateClassDefinition1 Api
 *    "class MyClass { }"
 *    is changed to
 *    "class UpdateIdent1 { }"
 */
es2panda_AstNode *TransformUpdateClassDefinition1(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        es2panda_AstNode *Ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdateIdent1"));
        auto modifiers = g_impl->ClassDefinitionModifiersConst(g_ctx, ast);
        es2panda_AstNode *newnode =
            g_impl->UpdateClassDefinition1(g_ctx, ast, Ident, nullptr, 0, modifiers, MODIFIER_FLAGS_NONE);
        g_impl->AstNodeSetParent(g_ctx, Ident, newnode);
        return newnode;
    }
    return ast;
}

/*
 *    Test CreateClassDefinition2 Api
 *    "class MyClass { }"
 *    is changed to
 *    "class CreateIdent2 { }"
 */
es2panda_AstNode *TransformCreateClassDefinition2(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        es2panda_AstNode *Ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("CreateIdent2"));
        auto modifiers = g_impl->ClassDefinitionModifiersConst(g_ctx, ast);
        es2panda_AstNode *newnode = g_impl->CreateClassDefinition2(g_ctx, Ident, modifiers, MODIFIER_FLAGS_NONE);
        g_impl->AstNodeSetParent(g_ctx, Ident, newnode);
        return newnode;
    }
    return ast;
}

/*
 *    TEST AST NODE API
 */
static bool TestAstNodeApi(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (g_impl->AstNodeIsDefiniteConst(context, ast)) {
        std::cerr << "Not definite" << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsSynchronizedConst(context, ast)) {
        std::cerr << "Not synchronized" << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsInternalConst(context, ast)) {
        std::cerr << "Not internal" << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsNativeConst(context, ast)) {
        std::cerr << "Not native" << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsDefaultExportedConst(context, ast)) {
        std::cerr << "Not default exported" << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsExportedTypeConst(context, ast)) {
        std::cerr << "Not exported type" << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsDeclareConst(context, ast)) {
        std::cerr << "Not declare" << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsInConst(context, ast)) {
        std::cerr << "Not in" << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsOutConst(context, ast)) {
        std::cerr << "Not out" << std::endl;
        return false;
    }

    return true;
}

bool IsNeedNode(es2panda_AstNode *ast)
{
    if (g_impl->IsMethodDefinition(ast)) {
        if (METHOD_DEFINITION_KIND_METHOD == g_impl->MethodDefinitionKindConst(g_ctx, ast)) {
            return true;
        }
    }
    return false;
}

/*
 *    Test AstNode Api
 */
static bool TestAstNodeApiHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!TestAstNodeApi(context, ast)) {
        std::cerr << "Fail to test ast node api." << std::endl;
        return false;
    }

    if (g_impl->AstNodeIsSetterConst(context, ast)) {
        std::cerr << "Is setter" << std::endl;
        return false;
    }

    if (g_impl->AstNodeHasExportAliasConst(context, ast)) {
        std::cerr << "Has export alias" << std::endl;
        return false;
    }

    if (!g_impl->AstNodeIsScopeBearerConst(context, ast)) {
        std::cerr << "Is scope bearer" << std::endl;
        return false;
    }

    g_impl->AstNodeClearScope(context, ast);
    g_impl->AstNodeTransformChildren(context, ast, TransformUpdateETSNewClassInstanceExpression1,
                                     const_cast<char *>("test"));
    g_impl->AstNodeTransformChildrenRecursivelyPreorder(context, ast, TransformUpdateETSNewClassInstanceExpression1,
                                                        const_cast<char *>("Preorder"));
    g_impl->AstNodeTransformChildrenRecursivelyPostorder(context, ast, TransformUpdateETSNewClassInstanceExpression1,
                                                         const_cast<char *>("Postorder"));
    if (g_impl->AstNodeIsAnyChildConst(context, ast, IsNeedNode)) {
        std::cerr << "Has no need node" << std::endl;
        return false;
    }
    return true;
}

/*
 *    Test Class Definition Api
 */
static bool TestClassDefinitionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!TestAstNodeApiHandle(context, ast)) {
        std::cerr << "Fail to test class definition." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindClassDefinition);
    if (classDefinition == nullptr) {
        return false;
    }
    const es2panda_AstNode *ctor = g_impl->ClassDefinitionCtorConst(context, classDefinition);
    if (ctor != nullptr) {
        std::cerr << "Fail to get class definition constructor." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateClassDefinition,
                                                const_cast<char *>("TransformCreateClassDefinition"));
    std::string str(g_impl->AstNodeDumpJSONConst(context, ast));
    if (str.find("CreateIdent") == std::string::npos) {
        std::cerr << "Fail to find CreateIdent" << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateClassDefinition1,
                                                const_cast<char *>("TransformUpdateClassDefinition1"));
    std::string str1(g_impl->AstNodeDumpJSONConst(context, ast));
    if (str1.find("UpdateIdent1") == std::string::npos) {
        std::cerr << "Fail to find UpdateIdent1" << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateClassDefinition2,
                                                const_cast<char *>("TransformCreateClassDefinition2"));
    std::string str2(g_impl->AstNodeDumpJSONConst(context, ast));
    if (str2.find("CreateIdent2") == std::string::npos) {
        std::cerr << "Fail to find CreateIdent2" << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, TestClassDefinitionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND