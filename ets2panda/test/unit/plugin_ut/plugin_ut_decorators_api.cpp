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
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 *   AstNodeAddDecorators
 *   AstNodeCanHaveDecoratorConst
 *   AstNodeDecoratorsPtrConst
 *   AstNodeDumpEtsSrcConst
 *   AstNodeDumpJSONConst
 *   AstNodeIsAnyChildConst
 *   AstNodeIsConstConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   AstNodeTransformChildrenRecursivelyPostorder
 *   AstNodeTransformChildrenRecursivelyPreorder
 *   ContextProgram
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateTSTypeAliasDeclaration1
 *   DestroyConfig
 *   IdentifierNameConst
 *   IsMethodDefinition
 *   IsTSTypeAliasDeclaration
 *   IsVariableDeclaration
 *   MethodDefinitionKindConst
 *   ProgramAst
 *   TSTypeAliasDeclarationAnnotations
 *   TSTypeAliasDeclarationSetAnnotations
 *   TSTypeAliasDeclarationSetTsTypeAnnotation
 *   TSTypeAliasDeclarationSetTypeParameters
 *   TSTypeAliasDeclarationTypeAnnotationConst
 *   UpdateTSTypeAliasDeclaration1
 *   VariableDeclarationDecoratorsConst
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_targetMethod = nullptr;
static es2panda_AstNode *g_constStatement = nullptr;
static es2panda_AstNode *aliasDeclaration = nullptr;
static auto g_source = std::string(R"(
 class MyClass {
   myMethod() {}
 }
 const a = 5;
 type foo = number;
 )");

es2panda_AstNode *FindClassMethod(es2panda_AstNode *ast)
{
    if (g_impl->IsMethodDefinition(ast)) {
        if (METHOD_DEFINITION_KIND_METHOD == g_impl->MethodDefinitionKindConst(g_ctx, ast)) {
            g_targetMethod = ast;
        }
    }
    return ast;
}

static void FindTSTypeAliasDeclaration(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeAliasDeclaration(ast)) {
        aliasDeclaration = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeAliasDeclaration);
}

static void FindConst(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindConst);
        return;
    }
    g_constStatement = ast;
}

es2panda_AstNode *FindMethod(es2panda_AstNode *ast)
{
    if (g_impl->IsMethodDefinition(ast)) {
        if (METHOD_DEFINITION_KIND_METHOD == g_impl->MethodDefinitionKindConst(g_ctx, ast)) {
            return ast;
        }
    }
    return ast;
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

static bool Check(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!g_impl->AstNodeCanHaveDecoratorConst(context, g_targetMethod, true)) {
        std::cerr << "Method should support decorators" << std::endl;
        return false;
    }

    size_t originalDecoratorsLen = 0;
    es2panda_AstNode **originalDecorators = g_impl->AstNodeDecoratorsPtrConst(context, ast, &originalDecoratorsLen);
    if (!originalDecorators || originalDecoratorsLen != 0) {
        std::cerr << "Initial decorator count should be 0" << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursivelyPreorder(context, ast, FindMethod, const_cast<char *>("Preorder"));
    g_impl->AstNodeTransformChildrenRecursivelyPostorder(context, ast, FindMethod, const_cast<char *>("Postorder"));
    g_impl->AstNodeIsAnyChildConst(context, ast, IsNeedNode);
    g_impl->AstNodeIterateConst(context, ast, FindConst);
    if (g_constStatement) {
        size_t returnTypeLen = 0;
        g_impl->VariableDeclarationDecoratorsConst(context, g_constStatement, &returnTypeLen);
        if (0 != returnTypeLen) {
            std::cerr << "Initial decorator count should be 0" << std::endl;
            return false;
        }
        bool bRet = g_impl->AstNodeIsConstConst(context, g_constStatement);
        if (bRet) {
            std::cerr << " The bRet should be false." << std::endl;
            return false;
        }
    }
    return true;
}

es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (ast == g_targetMethod) {
        es2panda_AstNode *decorator = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("decorator"));
        es2panda_AstNode *decorators[] = {decorator};
        g_impl->AstNodeAddDecorators(g_ctx, ast, decorators, 1);
        g_impl->AstNodeSetParent(g_ctx, decorator, ast);
    }
    return ast;
}

/*
 *    Test CreateTSTypeAliasDeclaration1 Api
 *    " type foo = number;"
 *    is changed to
 *    " type CreateIdent = number;"
 */
es2panda_AstNode *TransformCreateTSTypeAliasDeclaration1(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeAliasDeclaration(ast)) {
        es2panda_AstNode *Ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("CreateIdent"));
        es2panda_AstNode *annotations = g_impl->TSTypeAliasDeclarationTypeAnnotationConst(g_ctx, ast);
        es2panda_AstNode *newnode = g_impl->CreateTSTypeAliasDeclaration1(g_ctx, Ident);
        g_impl->AstNodeSetParent(g_ctx, Ident, newnode);
        g_impl->TSTypeAliasDeclarationSetTsTypeAnnotation(g_ctx, newnode, annotations);
        return newnode;
    }
    return ast;
}

/*
 *    Test UpdateTSTypeAliasDeclaration1 Api
 *    " type foo = number;"
 *    is changed to
 *    " type UpdateIdent = number;"
 */
es2panda_AstNode *TransformUpdateTSTypeAliasDeclaration1(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeAliasDeclaration(ast)) {
        es2panda_AstNode *Ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdateIdent"));
        es2panda_AstNode *annotations = g_impl->TSTypeAliasDeclarationTypeAnnotationConst(g_ctx, ast);
        es2panda_AstNode *newnode = g_impl->UpdateTSTypeAliasDeclaration1(g_ctx, ast, Ident);
        g_impl->AstNodeSetParent(g_ctx, Ident, newnode);
        g_impl->TSTypeAliasDeclarationSetTsTypeAnnotation(g_ctx, newnode, annotations);
        return newnode;
    }
    return ast;
}

/*
 *    Test TSTypeAliasDeclaration Api
 */
static bool TestTSTypeAliasDeclarationHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSTypeAliasDeclaration);
    if (aliasDeclaration == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateTSTypeAliasDeclaration1,
                                                const_cast<char *>("TransformCreateTSTypeAliasDeclaration1"));

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("CreateIdent") == std::string::npos) {
        std::cerr << "Fail to find CreateIdent" << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateTSTypeAliasDeclaration1,
                                                const_cast<char *>("TransformUpdateTSTypeAliasDeclaration1"));
    std::string str1(g_impl->AstNodeDumpJSONConst(context, ast));
    if (str1.find("UpdateIdent") == std::string::npos) {
        std::cerr << "Fail to find UpdateIdent" << std::endl;
        return false;
    }

    es2panda_AstNode *typeAnnotation = g_impl->TSTypeAliasDeclarationTypeAnnotationConst(g_ctx, aliasDeclaration);
    if (typeAnnotation == nullptr) {
        std::cerr << "Fail to get type annotation" << std::endl;
        return false;
    }
    g_impl->TSTypeAliasDeclarationSetTypeParameters(g_ctx, aliasDeclaration, typeAnnotation);

    size_t annotationsLen = 0;
    es2panda_AstNode **annotations =
        g_impl->TSTypeAliasDeclarationAnnotations(g_ctx, aliasDeclaration, &annotationsLen);
    if (typeAnnotation == nullptr) {
        std::cerr << "Fail to get annotations" << std::endl;
        return false;
    }

    g_impl->TSTypeAliasDeclarationSetAnnotations(g_ctx, aliasDeclaration, annotations, annotationsLen);
    return true;
}

static bool DecoratorHandler(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!context || !ast) {
        std::cerr << "Context or ast is nullptr" << std::endl;
        return false;
    }
    es2panda_AstNode *program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, FindClassMethod, const_cast<char *>("FindClass"));
    if (!g_targetMethod) {
        std::cerr << "Target method not found!" << std::endl;
        return false;
    }
    if (!Check(context, g_targetMethod)) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("Transform"));
    std::string modified = g_impl->AstNodeDumpJSONConst(g_ctx, program);
    if (modified.find("decorator") == std::string::npos) {
        std::cerr << "Decorator not added successfully" << std::endl;
        return false;
    }
    size_t newDecoratorsLen = 0;
    es2panda_AstNode **newDecorators = g_impl->AstNodeDecoratorsPtrConst(g_ctx, g_targetMethod, &newDecoratorsLen);
    if (newDecoratorsLen != 1) {
        std::cerr << "Decorator count mismatch. Expected 1, got " << newDecoratorsLen << std::endl;
        return false;
    }
    const char *decoratorName = g_impl->IdentifierNameConst(g_ctx, newDecorators[0]);
    if (strcmp(decoratorName, "decorator") != 0) {
        std::cerr << "Decorator name mismatch. Expected 'decorator', got " << decoratorName << std::endl;
        return false;
    }
    if (!TestTSTypeAliasDeclarationHandle(context, ast)) {
        std::cerr << "TestTSTypeAliasDeclarationHandle failed" << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, DecoratorHandler);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);
    return 0;
}
// NOLINTEND