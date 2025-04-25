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
 *   AnnotationUsageIrAddProperty
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIsExportedConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   CreateAnnotationDeclaration
 *   CreateAnnotationUsageIr1
 *   CreateClassProperty
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart1
 *   CreateIdentifier1
 *   CreateStringLiteral1
 *   DestroyConfig
 *   IsAnnotationDeclaration
 *   IsAnnotationUsage
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *annotationDeclaration = nullptr;
static es2panda_AstNode *annotationUsage = nullptr;

static std::string source = R"(
@interface FuncAuthor {
   authorName: string = "Jim"
}
@interface Major {
   authorName: string = "Tom"
}
@interface Component {}
class A {}
)";

static void FindAnnotationDeclaration(es2panda_AstNode *ast)
{
    if (!g_impl->IsAnnotationDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindAnnotationDeclaration);
        return;
    }
    annotationDeclaration = ast;
}

static void FindAnnotationUsage(es2panda_AstNode *ast)
{
    if (!g_impl->IsAnnotationUsage(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindAnnotationUsage);
        return;
    }
    annotationUsage = ast;
}

/*
 *  Test the CreateAnnotationDeclaration scene contents
 */
static es2panda_AstNode *CreateAnnotationDeclarationHandle()
{
    es2panda_AstNode *annotationId = CreateIdentifierFromString(g_ctx, const_cast<char *>("newComponent"));
    es2panda_AstNode *annotation = g_impl->CreateAnnotationDeclaration(g_ctx, annotationId);
    g_impl->AstNodeSetParent(g_ctx, annotationId, annotation);
    return annotation;
}

/*
 *  Test the CreateAnnotationUsageIr scene contents
 */
static es2panda_AstNode *CreateAnnotationUsageIrHandle()
{
    es2panda_AstNode *annotationName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("FuncAuthor"));
    es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("authorName"));
    es2panda_AstNode *value = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("Jack"));

    es2panda_AstNode *partname = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
    es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart1(g_ctx, partname);
    es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, part);
    g_impl->AstNodeSetParent(g_ctx, partname, reference);
    g_impl->AstNodeSetParent(g_ctx, part, reference);
    es2panda_AstNode *property =
        g_impl->CreateClassProperty(g_ctx, key, value, reference, Es2pandaModifierFlags::MODIFIER_FLAGS_PUBLIC, false);

    es2panda_AstNode **properties =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
    properties[0] = property;

    es2panda_AstNode *annotation = g_impl->CreateAnnotationUsageIr1(g_ctx, annotationName, properties, 1);

    g_impl->AstNodeSetParent(g_ctx, reference, property);
    g_impl->AstNodeSetParent(g_ctx, key, property);
    g_impl->AstNodeSetParent(g_ctx, value, property);
    g_impl->AstNodeSetParent(g_ctx, property, annotation);
    g_impl->AstNodeSetParent(g_ctx, annotationName, annotation);
    return annotation;
}

/*
 *  Test the content of the Stats scene property
 */
static bool StatsHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *createAannotation = CreateAnnotationUsageIrHandle();
    es2panda_AstNode *key = g_impl->CreateIdentifier1(context, const_cast<char *>("newAuthorName"));
    es2panda_AstNode *value = g_impl->CreateStringLiteral1(context, const_cast<char *>("Ar"));

    es2panda_AstNode *partname = g_impl->CreateIdentifier1(context, const_cast<char *>("string"));
    es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart1(context, partname);
    es2panda_AstNode *reference = g_impl->CreateETSTypeReference(context, part);
    g_impl->AstNodeSetParent(context, partname, reference);
    g_impl->AstNodeSetParent(context, part, reference);
    es2panda_AstNode *property = g_impl->CreateClassProperty(context, key, value, reference,
                                                             Es2pandaModifierFlags::MODIFIER_FLAGS_PUBLIC, false);

    es2panda_AstNode **properties =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(context, 1, sizeof(es2panda_AstNode *)));
    properties[0] = property;
    g_impl->AnnotationUsageIrAddProperty(context, createAannotation, property);
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *createAnnotationDecl = CreateAnnotationDeclarationHandle();
    PrependStatementToProgram(context, ast, createAnnotationDecl);
    g_impl->AstNodeIterateConst(context, ast, FindAnnotationDeclaration);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("@interface newComponent {}") == std::string::npos) {
        std::cout << "Fail to find create annotation value." << std::endl;
        return false;
    }

    es2panda_AstNode *createAnnotationUsage = CreateAnnotationUsageIrHandle();
    PrependStatementToProgram(context, ast, createAnnotationUsage);
    g_impl->AstNodeIterateConst(context, ast, FindAnnotationUsage);
    std::string create1Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1Str.find("@FuncAuthor({authorName:\"Jack\"})") == std::string::npos) {
        std::cout << "Fail to find create annotation value." << std::endl;
        return false;
    }

    if (!StatsHandle(context, ast)) {
        std::cout << "Fail to find stats value." << std::endl;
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