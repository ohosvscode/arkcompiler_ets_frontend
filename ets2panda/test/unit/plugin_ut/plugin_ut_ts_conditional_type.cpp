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
/*
 * Covered C API List:
 * AllocMemory
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeSetParent
 * AstNodeTransformChildrenRecursively
 * CreateClassProperty
 * CreateConfig
 * CreateContextFromString
 * CreateETSTypeReference
 * CreateETSTypeReferencePart1
 * CreateIdentifier1
 * CreateIdentifier2
 * CreateTSInterfaceBody
 * CreateTSInterfaceDeclaration
 * DestroyConfig
 * IsTSInterfaceBody
 * IsTSInterfaceDeclaration
 * TSInterfaceBodyBody
 * TSInterfaceBodyBodyConst
 * TSInterfaceBodyBodyPtr
 * UpdateTSInterfaceBody
 * UpdateTSInterfaceDeclaration
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *tsInterfaceBody = nullptr;
static es2panda_AstNode *tsInterfaceDeclaration = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
interface Obj {
  id: number;
}
)");

static void FindTSInterfaceBodyLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSInterfaceBody(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSInterfaceBodyLet);
        return;
    }
    tsInterfaceBody = ast;
}

static void FindTSInterfaceDeclarationLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsTSInterfaceDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTSInterfaceDeclarationLet);
        return;
    }
    tsInterfaceDeclaration = ast;
}

/*
 * Test the CreateTSInterfaceBody scene contents
 */
es2panda_AstNode *CreateTSInterfaceBodyHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsTSInterfaceDeclaration(ast)) {
        es2panda_AstNode *partIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, partIdent);
        es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, part1);

        es2panda_AstNode *propertyIdent = g_impl->CreateIdentifier2(g_ctx, const_cast<char *>("ID"), reference);
        es2panda_AstNode *classProperty = g_impl->CreateClassProperty(
            g_ctx, propertyIdent, nullptr, reference, Es2pandaModifierFlags::MODIFIER_FLAGS_NONE, false);

        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        properties[0] = classProperty;
        es2panda_AstNode *tsInterface = g_impl->CreateTSInterfaceBody(g_ctx, properties, 1);

        es2panda_AstNode *declIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Obj"));
        es2panda_AstNode *tsInterfaceDecl =
            g_impl->CreateTSInterfaceDeclaration(g_ctx, nullptr, 0, declIdent, nullptr, tsInterface, false, false);

        g_impl->AstNodeSetParent(g_ctx, partIdent, part1);
        g_impl->AstNodeSetParent(g_ctx, part1, reference);
        g_impl->AstNodeSetParent(g_ctx, propertyIdent, classProperty);
        g_impl->AstNodeSetParent(g_ctx, reference, classProperty);
        g_impl->AstNodeSetParent(g_ctx, classProperty, tsInterface);
        g_impl->AstNodeSetParent(g_ctx, declIdent, tsInterfaceDecl);
        g_impl->AstNodeSetParent(g_ctx, tsInterface, tsInterfaceDecl);
        return tsInterfaceDecl;
    }
    return ast;
}

/*
 * Test the UpdateTSInterfaceBody scene contents
 */
es2panda_AstNode *UpdateTSInterfaceBodyHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsTSInterfaceDeclaration(ast)) {
        es2panda_AstNode *partIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, partIdent);
        es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, part1);

        es2panda_AstNode *propertyIdent = g_impl->CreateIdentifier2(g_ctx, const_cast<char *>("updateID"), reference);
        es2panda_AstNode *classProperty = g_impl->CreateClassProperty(
            g_ctx, propertyIdent, nullptr, reference, Es2pandaModifierFlags::MODIFIER_FLAGS_NONE, false);

        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        properties[0] = classProperty;
        es2panda_AstNode *tsInterface = g_impl->UpdateTSInterfaceBody(g_ctx, ast, properties, 1);

        es2panda_AstNode *declIdent = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Obj"));
        es2panda_AstNode *tsInterfaceDecl =
            g_impl->UpdateTSInterfaceDeclaration(g_ctx, ast, nullptr, 0, declIdent, nullptr, tsInterface, false, false);

        g_impl->AstNodeSetParent(g_ctx, partIdent, part1);
        g_impl->AstNodeSetParent(g_ctx, part1, reference);
        g_impl->AstNodeSetParent(g_ctx, propertyIdent, classProperty);
        g_impl->AstNodeSetParent(g_ctx, reference, classProperty);
        g_impl->AstNodeSetParent(g_ctx, classProperty, tsInterface);
        g_impl->AstNodeSetParent(g_ctx, declIdent, tsInterfaceDecl);
        g_impl->AstNodeSetParent(g_ctx, tsInterface, tsInterfaceDecl);
        return tsInterfaceDecl;
    }
    return ast;
}

/*
 * Test the content of the StatsTSInterfaceBody scene property
 */
static bool StatsTSInterfaceBodyHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    size_t returnTypeLen = 1;
    es2panda_AstNode **body = g_impl->TSInterfaceBodyBody(context, tsInterfaceBody, &returnTypeLen);
    std::string bodyStr(g_impl->AstNodeDumpEtsSrcConst(context, *body));
    if (bodyStr.find("updateID: number;") == std::string::npos) {
        std::cout << "Fail to find create interfaceBody value." << std::endl;
        return false;
    }

    es2panda_AstNode **bodyConst = g_impl->TSInterfaceBodyBodyConst(context, tsInterfaceBody, &returnTypeLen);
    std::string bodyConstStr(g_impl->AstNodeDumpEtsSrcConst(context, *bodyConst));
    if (bodyConstStr.find("updateID: number;") == std::string::npos) {
        std::cout << "Fail to find create interfaceBodyConst value." << std::endl;
        return false;
    }

    es2panda_AstNode **bodyPtr = g_impl->TSInterfaceBodyBodyPtr(context, tsInterfaceBody, &returnTypeLen);
    std::string bodyPtrStr(g_impl->AstNodeDumpEtsSrcConst(context, *bodyPtr));
    if (bodyPtrStr.find("updateID: number;") == std::string::npos) {
        std::cout << "Fail to find create interfaceBodyPtr value." << std::endl;
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateTSInterfaceBodyHandle,
                                                const_cast<char *>("CreateTSInterfaceBodyHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSInterfaceBodyLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSInterfaceDeclarationLet);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("ID: number;") == std::string::npos) {
        std::cout << "Fail to find create conditional value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateTSInterfaceBodyHandle,
                                                const_cast<char *>("UpdateTSInterfaceBodyHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSInterfaceBodyLet);
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSInterfaceDeclarationLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("updateID: number;") == std::string::npos) {
        std::cout << "Fail to find update conditional value." << std::endl;
        return false;
    }

    if (!StatsTSInterfaceBodyHandle(context, ast)) {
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