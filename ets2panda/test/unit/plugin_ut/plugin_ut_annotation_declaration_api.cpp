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
 *   AnnotationDeclarationAddProperties
 *   AnnotationDeclarationAnnotations
 *   AnnotationDeclarationExpr
 *   AnnotationDeclarationExprConst
 *   AnnotationDeclarationInternalNameConst
 *   AnnotationDeclarationIsBytecodeRetentionConst
 *   AnnotationDeclarationIsRuntimeRetentionConst
 *   AnnotationDeclarationIsSourceRetentionConst
 *   AnnotationDeclarationProperties
 *   AnnotationDeclarationPropertiesConst
 *   AnnotationDeclarationPropertiesPtrConst
 *   AnnotationDeclarationSetAnnotations
 *   AnnotationDeclarationSetBytecodeRetention
 *   AnnotationDeclarationSetInternalName
 *   AnnotationDeclarationSetRuntimeRetention
 *   AnnotationDeclarationSetSourceRetention
 *   AstNodeDumpEtsSrcConst
 *   AstNodeDumpJSONConst
 *   AstNodeSetParent
 *   ContextProgram
 *   CreateAnnotationDeclaration
 *   CreateAnnotationDeclaration1
 *   CreateClassProperty
 *   CreateConfig
 *   CreateContextFromString
 *   CreateIdentifier1
 *   CreateStringLiteral1
 *   DestroyConfig
 *   ProgramAst
 *   UpdateAnnotationDeclaration
 *   UpdateAnnotationDeclaration1
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static std::string source = R"(
@Component()
class A {}
)";

/*
 *  Test the CreateAnnotationDeclaration scene contents
 */
static es2panda_AstNode *CreateAnnotationDeclarationHandle()
{
    es2panda_AstNode *annotationId = CreateIdentifierFromString(g_ctx, const_cast<char *>("Component"));
    es2panda_AstNode *annotation = g_impl->CreateAnnotationDeclaration(g_ctx, annotationId);
    g_impl->AstNodeSetParent(g_ctx, annotationId, annotation);
    return annotation;
}

/*
 *  Test the CreateAnnotationDeclaration1 scene contents
 */
static es2panda_AstNode *CreateAnnotationDeclaration1Handle()
{
    es2panda_AstNode *annotationName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Component1"));
    es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("path"));
    es2panda_AstNode *value = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("/api"));
    es2panda_AstNode *property =
        g_impl->CreateClassProperty(g_ctx, key, value, nullptr, Es2pandaModifierFlags::MODIFIER_FLAGS_PRIVATE, false);
    es2panda_AstNode **properties =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
    properties[0] = property;

    es2panda_AstNode *annotation = g_impl->CreateAnnotationDeclaration1(g_ctx, annotationName, properties, 1);

    g_impl->AstNodeSetParent(g_ctx, key, property);
    g_impl->AstNodeSetParent(g_ctx, value, property);
    g_impl->AstNodeSetParent(g_ctx, property, annotation);
    g_impl->AstNodeSetParent(g_ctx, annotationName, annotation);
    return annotation;
}

/*
 *  Test the UpdateAnnotationDeclaration scene contents
 */
static es2panda_AstNode *UpdateAnnotationDeclarationHandle()
{
    es2panda_AstNode *annotationId = CreateIdentifierFromString(g_ctx, const_cast<char *>("updateComponent"));
    es2panda_AstNode *programNode = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    es2panda_AstNode *annotation = g_impl->UpdateAnnotationDeclaration(g_ctx, programNode, annotationId);
    g_impl->AstNodeSetParent(g_ctx, annotationId, annotation);
    return annotation;
}

/*
 *  Test the UpdateAnnotationDeclaration1 scene contents
 */
static es2panda_AstNode *UpdateAnnotationDeclaration1Handle()
{
    es2panda_AstNode *programNode = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    es2panda_AstNode *annotationName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateComponent1"));
    es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("path"));
    es2panda_AstNode *value = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("/api"));
    es2panda_AstNode *property =
        g_impl->CreateClassProperty(g_ctx, key, value, nullptr, Es2pandaModifierFlags::MODIFIER_FLAGS_PRIVATE, false);
    es2panda_AstNode **properties =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
    properties[0] = property;

    es2panda_AstNode *annotation =
        g_impl->UpdateAnnotationDeclaration1(g_ctx, programNode, annotationName, properties, 1);

    g_impl->AstNodeSetParent(g_ctx, key, property);
    g_impl->AstNodeSetParent(g_ctx, value, property);
    g_impl->AstNodeSetParent(g_ctx, property, annotation);
    g_impl->AstNodeSetParent(g_ctx, annotationName, annotation);
    return annotation;
}

/*
 *  Test the content of the StatsAnnotationDeclaration scene property
 */
static bool StatsAnnotationDeclarationHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *updatAannotation1 = UpdateAnnotationDeclaration1Handle();
    size_t len = 1;
    es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newPath"));
    es2panda_AstNode *value = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("newApi"));
    es2panda_AstNode *property =
        g_impl->CreateClassProperty(g_ctx, key, value, nullptr, Es2pandaModifierFlags::MODIFIER_FLAGS_PRIVATE, false);
    es2panda_AstNode **properties =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
    properties[0] = property;
    g_impl->AnnotationDeclarationAddProperties(context, updatAannotation1, &property, 1);
    es2panda_AstNode **proper = g_impl->AnnotationDeclarationProperties(context, updatAannotation1, &len);
    es2panda_AstNode **properConst = g_impl->AnnotationDeclarationPropertiesConst(context, updatAannotation1, &len);
    es2panda_AstNode **properPtrConst =
        g_impl->AnnotationDeclarationPropertiesPtrConst(context, updatAannotation1, &len);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *proper), g_impl->AstNodeDumpEtsSrcConst(context, property)) ||
        strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *properConst),
               g_impl->AstNodeDumpEtsSrcConst(context, property)) ||
        strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *properPtrConst),
               g_impl->AstNodeDumpEtsSrcConst(context, property)) != 0) {
        return false;
    }

    g_impl->AnnotationDeclarationSetAnnotations(context, updatAannotation1, properties, 1);
    es2panda_AstNode **annotations = g_impl->AnnotationDeclarationAnnotations(context, updatAannotation1, &len);
    es2panda_AstNode **annotationsConst =
        g_impl->AnnotationDeclarationPropertiesConst(context, updatAannotation1, &len);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *annotations),
               g_impl->AstNodeDumpEtsSrcConst(context, property)) ||
        strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *annotationsConst),
               g_impl->AstNodeDumpEtsSrcConst(context, property)) != 0) {
        return false;
    }
    return true;
}

/*
 *  Test the content of the StatsAnnotationDeclaration1 scene property
 */
static bool StatsAnnotationDeclaration1Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *updatAannotation1 = UpdateAnnotationDeclaration1Handle();
    g_impl->AnnotationDeclarationSetInternalName(context, ast, const_cast<char *>("setComponent"));
    const char *internalName = g_impl->AnnotationDeclarationInternalNameConst(context, ast);
    if (strcmp(internalName, "setComponent") != 0) {
        return false;
    }

    es2panda_AstNode *expr = g_impl->AnnotationDeclarationExpr(context, updatAannotation1);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, expr), "updateComponent1") != 0) {
        return false;
    }

    const es2panda_AstNode *exprConst = g_impl->AnnotationDeclarationExprConst(context, updatAannotation1);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(exprConst)),
               "updateComponent1") != 0) {
        return false;
    }

    g_impl->AnnotationDeclarationSetRuntimeRetention(context, updatAannotation1);
    if (!g_impl->AnnotationDeclarationIsRuntimeRetentionConst(context, updatAannotation1)) {
        return false;
    }

    g_impl->AnnotationDeclarationSetSourceRetention(context, updatAannotation1);
    if (!g_impl->AnnotationDeclarationIsSourceRetentionConst(context, updatAannotation1)) {
        return false;
    }

    g_impl->AnnotationDeclarationSetBytecodeRetention(context, updatAannotation1);
    if (!g_impl->AnnotationDeclarationIsBytecodeRetentionConst(context, updatAannotation1)) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    es2panda_AstNode *programNode = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    es2panda_AstNode *createAnnotation = CreateAnnotationDeclarationHandle();
    PrependStatementToProgram(context, programNode, createAnnotation);
    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("@interface Component {}") == std::string::npos) {
        std::cout << "Fail to find create annotation value." << std::endl;
        return false;
    }

    es2panda_AstNode *updatAannotation = UpdateAnnotationDeclarationHandle();
    PrependStatementToProgram(context, programNode, updatAannotation);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("@interface updateComponent {}") == std::string::npos) {
        std::cout << "Fail to find update annotation value." << std::endl;
        return false;
    }

    es2panda_AstNode *createAnnotation1 = CreateAnnotationDeclaration1Handle();
    PrependStatementToProgram(context, programNode, createAnnotation1);
    std::string create1Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (create1Str.find("@interface Component1") == std::string::npos) {
        std::cout << "Fail to find create1 annotation value." << std::endl;
        return false;
    }

    es2panda_AstNode *updatAannotation1 = UpdateAnnotationDeclaration1Handle();
    PrependStatementToProgram(context, programNode, updatAannotation1);
    std::string update1Str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (update1Str.find("@interface updateComponent1") == std::string::npos) {
        std::cout << "Fail to find update1 annotation value." << std::endl;
        return false;
    }

    if (!StatsAnnotationDeclarationHandle(context, ast)) {
        return false;
    }

    if (!StatsAnnotationDeclaration1Handle(context, ast)) {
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