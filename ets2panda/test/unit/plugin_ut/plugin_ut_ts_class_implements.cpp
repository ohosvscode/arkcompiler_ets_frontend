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
/* *
 * Covered C API List:
 * CreateTSClassImplements
 * UpdateTSClassImplements
 * CreateTSClassImplements1
 * UpdateTSClassImplements1
 * TSClassImplementsExpr
 * TSClassImplementsTypeParametersConst
 * CreateConfig
 * CreateContextFromString
 * ProgramAst
 * ContextProgram
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeTransformChildrenRecursively
 * AstNodeSetParent
 * DestroyConfig
 * CreateNumberLiteral1
 * GetImpl
 * Test
 * IsTSClassImplements
 * CreateIdentifier1
 * CreateETSTypeReferencePart
 * CreateETSTypeReference
 * TSInterfaceDeclarationBody
 * CreateTSInterfaceDeclaration
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_tsClassImplements = nullptr;

// Define the MyInterface
static auto g_source = std::string("interface MyInterface {} class MyClass implements MyInterface {}");
enum ENUM_OPERATOR { OPERATOR_NONE = 0, OPERATOR_CREATE, OPERATOR_UPDATE, OPERATOR_CREATE1, OPERATOR_UPDATE1 };

static ENUM_OPERATOR g_label = OPERATOR_NONE;
static void FindTSClassImplements(es2panda_AstNode *ast)
{
    if (g_impl->IsTSClassImplements(ast)) {
        g_tsClassImplements = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSClassImplements);
}

/*
 * Test TSClassImplements CAPIs besides create and update
 */
static bool Check(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (!context || !ast) {
        std::cerr << "context or ast is nullptr" << std::endl;
        return false;
    }
    if (!g_impl->TSClassImplementsExpr(g_ctx, ast)) {
        std::cerr << "TSClassImplementsExpr is nullptr" << std::endl;
        return false;
    }
    if (!g_impl->TSClassImplementsTypeParametersConst(g_ctx, ast)) {
        std::cerr << "TSClassImplementsTypeParametersConst is nullptr" << std::endl;
        return false;
    }
    return true;
}

es2panda_AstNode *TransformTSClassImplements(es2panda_AstNode *ast)
{
    if (g_label == OPERATOR_CREATE) {
        es2panda_AstNode *newIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("NewInterface"));
        es2panda_AstNode *newTypeReferencePart =
            g_impl->CreateETSTypeReferencePart(g_ctx, newIdentifier, nullptr, nullptr);
        es2panda_AstNode *newExpression = g_impl->CreateETSTypeReference(g_ctx, newTypeReferencePart);
        es2panda_AstNode *newTypeParameters = nullptr;
        es2panda_AstNode *newTSClassImplements =
            g_impl->CreateTSClassImplements(g_ctx, newExpression, newTypeParameters);
        g_impl->AstNodeSetParent(g_ctx, newExpression, newTSClassImplements);
        if (newTypeParameters) {
            g_impl->AstNodeSetParent(g_ctx, newTypeParameters, newTSClassImplements);
        }
        return newTSClassImplements;
    } else if (g_label == OPERATOR_UPDATE) {
        es2panda_AstNode *newIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdatedInterface"));
        es2panda_AstNode *newTypeReferencePart =
            g_impl->CreateETSTypeReferencePart(g_ctx, newIdentifier, nullptr, nullptr);
        es2panda_AstNode *newExpression = g_impl->CreateETSTypeReference(g_ctx, newTypeReferencePart);
        es2panda_AstNode *newTypeParameters = nullptr;
        es2panda_AstNode *newTSClassImplements =
            g_impl->UpdateTSClassImplements(g_ctx, ast, newExpression, newTypeParameters);
        g_impl->AstNodeSetParent(g_ctx, newExpression, newTSClassImplements);
        if (newTypeParameters) {
            g_impl->AstNodeSetParent(g_ctx, newTypeParameters, newTSClassImplements);
        }
        return newTSClassImplements;
    } else if (g_label == OPERATOR_CREATE1) {
        es2panda_AstNode *newIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("NewInterface1"));
        es2panda_AstNode *newTypeReferencePart =
            g_impl->CreateETSTypeReferencePart(g_ctx, newIdentifier, nullptr, nullptr);
        es2panda_AstNode *newExpression = g_impl->CreateETSTypeReference(g_ctx, newTypeReferencePart);
        es2panda_AstNode *newTSClassImplements = g_impl->CreateTSClassImplements1(g_ctx, newExpression);
        g_impl->AstNodeSetParent(g_ctx, newExpression, newTSClassImplements);
        return newTSClassImplements;
    } else if (g_label == OPERATOR_UPDATE1) {
        es2panda_AstNode *newIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdatedInterface1"));
        es2panda_AstNode *newTypeReferencePart =
            g_impl->CreateETSTypeReferencePart(g_ctx, newIdentifier, nullptr, nullptr);
        es2panda_AstNode *newExpression = g_impl->CreateETSTypeReference(g_ctx, newTypeReferencePart);
        es2panda_AstNode *newTSClassImplements = g_impl->UpdateTSClassImplements1(g_ctx, ast, newExpression);
        g_impl->AstNodeSetParent(g_ctx, newExpression, newTSClassImplements);
        return newTSClassImplements;
    }
    return ast;
}

es2panda_AstNode *TransformTSInterfaceDeclaration(es2panda_AstNode *ast)
{
    if (g_label == OPERATOR_CREATE) {
        es2panda_AstNode *newIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("NewInterface"));
        es2panda_AstNode *body = g_impl->TSInterfaceDeclarationBody(g_ctx, ast);
        es2panda_AstNode *newNode =
            g_impl->CreateTSInterfaceDeclaration(g_ctx, nullptr, 0, newIdentifier, nullptr, body, false, false);
        g_impl->AstNodeSetParent(g_ctx, newIdentifier, newNode);
        g_impl->AstNodeSetParent(g_ctx, body, newNode);
        return newNode;
    } else if (g_label == OPERATOR_UPDATE) {
        es2panda_AstNode *newIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdatedInterface"));
        es2panda_AstNode *body = g_impl->TSInterfaceDeclarationBody(g_ctx, ast);
        es2panda_AstNode *newNode =
            g_impl->CreateTSInterfaceDeclaration(g_ctx, nullptr, 0, newIdentifier, nullptr, body, false, false);
        g_impl->AstNodeSetParent(g_ctx, newIdentifier, newNode);
        g_impl->AstNodeSetParent(g_ctx, body, newNode);
        return newNode;
    } else if (g_label == OPERATOR_CREATE1) {
        es2panda_AstNode *newIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("NewInterface1"));
        es2panda_AstNode *body = g_impl->TSInterfaceDeclarationBody(g_ctx, ast);
        es2panda_AstNode *newNode =
            g_impl->CreateTSInterfaceDeclaration(g_ctx, nullptr, 0, newIdentifier, nullptr, body, false, false);
        g_impl->AstNodeSetParent(g_ctx, newIdentifier, newNode);
        g_impl->AstNodeSetParent(g_ctx, body, newNode);
        return newNode;
    } else if (g_label == OPERATOR_UPDATE1) {
        es2panda_AstNode *newIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("UpdatedInterface1"));
        es2panda_AstNode *body = g_impl->TSInterfaceDeclarationBody(g_ctx, ast);
        es2panda_AstNode *newNode =
            g_impl->CreateTSInterfaceDeclaration(g_ctx, nullptr, 0, newIdentifier, nullptr, body, false, false);
        g_impl->AstNodeSetParent(g_ctx, newIdentifier, newNode);
        g_impl->AstNodeSetParent(g_ctx, body, newNode);
        return newNode;
    }
    return ast;
}

es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsTSClassImplements(ast)) {
        return TransformTSClassImplements(ast);
    } else if (g_impl->IsTSInterfaceDeclaration(ast)) {
        return TransformTSInterfaceDeclaration(ast);
    }
    return ast;
}

/*
 * test create TSClassImplements
 * "class MyClass implements MyInterface {}" is changed to "class MyClass implements NewInterface {}"
 */
static bool CreateTSClassImplementsHandle(es2panda_AstNode *ast)
{
    g_label = OPERATOR_CREATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("class MyClass implements NewInterface");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to create TSClassImplements." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

/*
 * update TSClassImplements
 * "class MyClass implements NewInterface {}" is changed to "class MyClass implements UpdatedInterface {}"
 */
static bool UpdateTSClassImplementsHandle(es2panda_AstNode *ast)
{
    if (!g_tsClassImplements) {
        std::cerr << "g_tsClassImplements not found!" << std::endl;
        return false;
    }
    g_label = OPERATOR_UPDATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("class MyClass implements UpdatedInterface");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update TSClassImplements." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

/*
 * test create TSClassImplements1
 * "class MyClass implements MyInterface {}" is changed to "class MyClass implements NewInterface1 {}"
 */
static bool CreateTSClassImplements1Handle(es2panda_AstNode *ast)
{
    g_label = OPERATOR_CREATE1;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("class MyClass implements NewInterface1");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to create TSClassImplements1." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

/*
 * update TSClassImplements1
 * "class MyClass implements NewInterface1 {}" is changed to "class MyClass implements UpdatedInterface1 {}"
 */
static bool UpdateTSClassImplements1Handle(es2panda_AstNode *ast)
{
    if (!g_tsClassImplements) {
        std::cerr << "g_tsClassImplements not found!" << std::endl;
        return false;
    }
    g_label = OPERATOR_UPDATE1;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("class MyClass implements UpdatedInterface1");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update TSClassImplements1." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

static bool TSClassImplementsHandler(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSClassImplements);
    if (!g_tsClassImplements) {
        std::cerr << "g_tsClassImplements not found!" << std::endl;
        return false;
    }
    if (!Check(context, ast)) {
        return false;
    }
    if (!CreateTSClassImplementsHandle(ast)) {
        return false;
    }
    if (!UpdateTSClassImplementsHandle(ast)) {
        return false;
    }
    if (!CreateTSClassImplements1Handle(ast)) {
        return false;
    }
    if (!UpdateTSClassImplements1Handle(ast)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, TSClassImplementsHandler);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
