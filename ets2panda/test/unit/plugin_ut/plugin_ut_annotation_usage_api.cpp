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
 *   AnnotationUsageIrExpr
 *   AnnotationUsageIrGetBaseNameConst
 *   AnnotationUsageIrProperties
 *   AnnotationUsageIrPropertiesConst
 *   AnnotationUsageIrPropertiesPtrConst
 *   AnnotationUsageIrSetProperties
 *   AnnotationUsageIrSetScope
 *   AstNodeDumpEtsSrcConst
 *   AstNodeScopeConst
 *   AstNodeSetParent
 *   ContextProgram
 *   CreateAnnotationUsageIr
 *   CreateAnnotationUsageIr1
 *   CreateClassProperty
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart1
 *   CreateIdentifier1
 *   CreateStringLiteral1
 *   DestroyConfig
 *   ProgramAst
 *   UpdateAnnotationUsageIr
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static std::string source = R"(
@interface FuncAuthor {
   authorName: string = "Jim"
}
@interface Major {
   authorName: string = "Tom"
}
)";

/*
 *  Test the CreateAnnotationUsageIr scene contents
 */
static es2panda_AstNode *CreateAnnotationUsageIrHandle()
{
    es2panda_AstNode *annotationId = CreateIdentifierFromString(g_ctx, const_cast<char *>("FuncAuthor"));
    es2panda_AstNode *annotation = g_impl->CreateAnnotationUsageIr(g_ctx, annotationId);
    g_impl->AstNodeSetParent(g_ctx, annotationId, annotation);
    return annotation;
}

/*
 *  Test the CreateAnnotationUsageIr1 scene contents
 */
static es2panda_AstNode *CreateAnnotationUsageIr1Handle()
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
 *  Test the UpdateAnnotationUsageIr scene contents
 */
static es2panda_AstNode *UpdateAnnotationUsageIrHandle()
{
    es2panda_AstNode *annotationId = CreateIdentifierFromString(g_ctx, const_cast<char *>("Major"));
    es2panda_AstNode *programNode = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    es2panda_AstNode *annotation = g_impl->UpdateAnnotationUsageIr(g_ctx, programNode, annotationId);
    g_impl->AstNodeSetParent(g_ctx, annotationId, annotation);
    return annotation;
}

/*
 *  Test the UpdateAnnotationUsageIr1 scene contents
 */
static es2panda_AstNode *UpdateAnnotationUsageIr1Handle()
{
    es2panda_AstNode *annotationName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("FuncAuthor"));
    es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("authorName"));
    es2panda_AstNode *value = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("Mack"));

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
 *  Test the content of the StatsAnnotationUsageIr scene property
 */
static bool StatsAnnotationUsageIrHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    size_t len = 0;
    es2panda_AstNode *createAannotation1 = CreateAnnotationUsageIr1Handle();
    es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newAuthorName"));
    es2panda_AstNode *value = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("Ar"));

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

    g_impl->AnnotationUsageIrSetProperties(context, createAannotation1, properties, 1);
    es2panda_AstNode **annotations = g_impl->AnnotationUsageIrProperties(context, createAannotation1, &len);
    es2panda_AstNode **annotationsConst = g_impl->AnnotationUsageIrPropertiesConst(context, createAannotation1, &len);
    es2panda_AstNode **annotationsPtr = g_impl->AnnotationUsageIrPropertiesPtrConst(context, createAannotation1, &len);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *annotations),
               g_impl->AstNodeDumpEtsSrcConst(context, property)) ||
        strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *annotationsConst),
               g_impl->AstNodeDumpEtsSrcConst(context, property)) ||
        strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *annotationsPtr),
               g_impl->AstNodeDumpEtsSrcConst(context, property)) != 0) {
        return false;
    }

    es2panda_AstNode *annotationsExpr = g_impl->AnnotationUsageIrExpr(context, createAannotation1);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, annotationsExpr), "FuncAuthor") != 0) {
        return false;
    }

    es2panda_AstNode *baseName = g_impl->AnnotationUsageIrGetBaseNameConst(context, createAannotation1);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, baseName), "FuncAuthor") != 0) {
        return false;
    }

    if (auto scope = g_impl->AstNodeScopeConst(g_ctx, ast)) {
        g_impl->AnnotationUsageIrSetScope(g_ctx, createAannotation1, scope);
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *programNode = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    es2panda_AstNode *createAnnotation = CreateAnnotationUsageIrHandle();
    PrependStatementToProgram(context, programNode, createAnnotation);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("@FuncAuthor()") == std::string::npos) {
        std::cout << "Fail to find create annotation value." << std::endl;
        return false;
    }

    es2panda_AstNode *updatAannotation = UpdateAnnotationUsageIrHandle();
    PrependStatementToProgram(context, programNode, updatAannotation);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("@Major()") == std::string::npos) {
        std::cout << "Fail to find update annotation value." << std::endl;
        return false;
    }

    es2panda_AstNode *createAnnotation1 = CreateAnnotationUsageIr1Handle();
    PrependStatementToProgram(context, programNode, createAnnotation1);
    std::string create1Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1Str.find("@FuncAuthor({authorName:\"Jack\"})") == std::string::npos) {
        std::cout << "Fail to find create1 annotation value." << std::endl;
        return false;
    }

    es2panda_AstNode *updatAannotation1 = UpdateAnnotationUsageIr1Handle();
    PrependStatementToProgram(context, programNode, updatAannotation1);
    std::string update1Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update1Str.find("@FuncAuthor({authorName:\"Mack\"})") == std::string::npos) {
        std::cout << "Fail to find update1 annotation value." << std::endl;
        return false;
    }

    if (!StatsAnnotationUsageIrHandle(context, ast)) {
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