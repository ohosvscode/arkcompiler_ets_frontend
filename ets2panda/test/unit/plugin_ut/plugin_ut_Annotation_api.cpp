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
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 *
 *   es2panda_AstNode *(*CreateAnnotationDeclaration)(es2panda_Context *context, es2panda_AstNode *expr);
 *   es2panda_AstNode *(*UpdateAnnotationDeclaration)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                    es2panda_AstNode *expr);
 *   es2panda_AstNode *(*CreateAnnotationDeclaration1)(es2panda_Context *context, es2panda_AstNode *expr,
 *                                                     es2panda_AstNode **properties, size_t propertiesLen);
 *   es2panda_AstNode *(*UpdateAnnotationDeclaration1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                     es2panda_AstNode *expr, es2panda_AstNode **properties,
 *                                                     size_t propertiesLen);
 *   const char *(*AnnotationDeclarationInternalNameConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void (*AnnotationDeclarationSetInternalName)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                char *internalName);
 *   const es2panda_AstNode *(*AnnotationDeclarationExprConst)(es2panda_Context *context,
 *                                                             es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*AnnotationDeclarationExpr)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*AnnotationDeclarationProperties)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                         size_t *returnTypeLen);
 *   es2panda_AstNode **(*AnnotationDeclarationPropertiesConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance,
 *                                                              size_t *returnTypeLen);
 *   es2panda_AstNode **(*AnnotationDeclarationPropertiesPtrConst)(es2panda_Context *context,
 *                                                                 es2panda_AstNode *classInstance,
 *                                                                 size_t *returnTypeLen);
 *   void (*AnnotationDeclarationAddProperties)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                              es2panda_AstNode **properties, size_t propertiesLen);
 *   es2panda_AstNode *(*AnnotationDeclarationGetBaseNameConst)(es2panda_Context *context,
 *                                                              es2panda_AstNode *classInstance);
 *   bool AnnotationDeclarationIsSourceRetentionConst(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool AnnotationDeclarationIsBytecodeRetentionConst(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   bool AnnotationDeclarationIsRuntimeRetentionConst(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void AnnotationDeclarationSetSourceRetention(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void AnnotationDeclarationSetBytecodeRetention(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   void AnnotationDeclarationSetRuntimeRetention(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **AnnotationDeclarationAnnotations(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                       size_t *returnTypeLen);
 *   es2panda_AstNode **AnnotationDeclarationAnnotationsConst(es2panda_Context *context,
 *                                                            es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *   void AnnotationDeclarationSetAnnotations(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                            es2panda_AstNode **annotations, size_t annotationsLen);
 *   es2panda_AstNode *(*CreateAnnotationUsageIr)(es2panda_Context *context, es2panda_AstNode *expr);
 *   es2panda_AstNode *(*UpdateAnnotationUsageIr)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                es2panda_AstNode *expr);
 *   es2panda_AstNode *(*CreateAnnotationUsageIr1)(es2panda_Context *context, es2panda_AstNode *expr,
 *                                                 es2panda_AstNode **properties, size_t propertiesLen);
 *   es2panda_AstNode *(*UpdateAnnotationUsageIr1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                                 es2panda_AstNode *expr, es2panda_AstNode **properties,
 *                                                 size_t propertiesLen);
 *   es2panda_AstNode *(*AnnotationUsageIrExpr)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode **(*AnnotationUsageIrProperties)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                     size_t *returnTypeLen);
 *   es2panda_AstNode **(*AnnotationUsageIrPropertiesConst)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                                          size_t *returnTypeLen);
 *   es2panda_AstNode **(*AnnotationUsageIrPropertiesPtrConst)(es2panda_Context *context,
 *                                                             es2panda_AstNode *classInstance, size_t *returnTypeLen);
 *   void (*AnnotationUsageIrSetProperties)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                          es2panda_AstNode **properties, size_t propertiesLen);
 *   void (*AnnotationUsageIrSetScope)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                     es2panda_Scope *scope);
 *   es2panda_AstNode *(*AnnotationUsageIrGetBaseNameConst)(es2panda_Context *context,
 *                                                          es2panda_AstNode *classInstance);
 *
 */

static es2panda_Impl *impl = nullptr;

static es2panda_AstNode *letStatement = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

static void FindLet(es2panda_AstNode *ast)
{
    if (!impl->IsVariableDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindLet);
        return;
    }
    letStatement = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!impl->IsMethodDefinition(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    auto scriptFunc = impl->MethodDefinitionFunction(ctx, ast);
    if (scriptFunc == nullptr ||
        std::string("main") != impl->IdentifierName(ctx, impl->ScriptFunctionId(ctx, scriptFunc))) {
        return;
    }
    mainScriptFunc = scriptFunc;
}

static bool AnnotationDeclaration(es2panda_Context *context, es2panda_AstNode *annotationDecl1, size_t *propertiesLen)
{
    impl->AnnotationDeclarationSetSourceRetention(context, annotationDecl1);
    if (impl->AnnotationDeclarationIsSourceRetentionConst(context, annotationDecl1)) {
        return false;
    }
    impl->AnnotationDeclarationSetBytecodeRetention(context, annotationDecl1);
    if (impl->AnnotationDeclarationIsBytecodeRetentionConst(context, annotationDecl1)) {
        return false;
    }
    impl->AnnotationDeclarationSetRuntimeRetention(context, annotationDecl1);
    if (impl->AnnotationDeclarationIsRuntimeRetentionConst(context, annotationDecl1)) {
        return false;
    }

    es2panda_AstNode *baseName = impl->AnnotationDeclarationGetBaseNameConst(context, annotationDecl1);
    std::cout << impl->AstNodeDumpJSONConst(context, baseName) << std::endl;
    es2panda_AstNode *baseNameConst = impl->AnnotationDeclarationGetBaseNameConst(context, annotationDecl1);
    std::cout << impl->AstNodeDumpJSONConst(context, baseNameConst) << std::endl;

    es2panda_AstNode **annotations = impl->AnnotationDeclarationAnnotations(context, annotationDecl1, propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, *annotations) << std::endl;
    es2panda_AstNode **annotationsConst =
        impl->AnnotationDeclarationAnnotationsConst(context, annotationDecl1, propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, *annotationsConst) << std::endl;
    return true;
}

static bool AnnotationDeclarationHandle(es2panda_Context *context)
{
    es2panda_AstNode *annotationName = impl->CreateIdentifier1(context, const_cast<char *>("Test"));
    es2panda_AstNode *annotationDecl = impl->CreateAnnotationDeclaration(context, annotationName);
    std::cout << impl->AstNodeDumpJSONConst(context, annotationDecl) << std::endl;
    if (!impl->IsAnnotationDeclaration(annotationDecl)) {
        return false;
    }

    es2panda_AstNode *updateDecl = impl->UpdateAnnotationDeclaration(context, annotationDecl, annotationName);
    std::cout << impl->AstNodeDumpJSONConst(context, updateDecl) << std::endl;

    es2panda_AstNode *annotationName1 = impl->CreateIdentifier1(context, const_cast<char *>("RequestMapping"));
    es2panda_AstNode *key = impl->CreateIdentifier1(context, const_cast<char *>("path"));
    es2panda_AstNode *value = impl->CreateStringLiteral1(context, const_cast<char *>("/api"));
    es2panda_AstNode *property = impl->CreateProperty(context, key, value);
    es2panda_AstNode *properties[] = {property};
    size_t propertiesLen = sizeof(properties) / sizeof(properties[0]);
    es2panda_AstNode *annotationDecl1 =
        impl->CreateAnnotationDeclaration1(context, annotationName1, properties, propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, annotationDecl1) << std::endl;

    es2panda_AstNode *updateDecl1 =
        impl->UpdateAnnotationDeclaration1(context, annotationDecl, annotationName, properties, propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, updateDecl1) << std::endl;

    impl->AnnotationDeclarationSetAnnotations(context, annotationDecl1, properties, propertiesLen);
    impl->AnnotationDeclarationSetInternalName(context, annotationDecl1, const_cast<char *>("Internal"));

    const es2panda_AstNode *exprConst = impl->AnnotationDeclarationExprConst(context, annotationDecl);
    std::cout << impl->AstNodeDumpJSONConst(context, const_cast<es2panda_AstNode *>(exprConst)) << std::endl;
    es2panda_AstNode *expr = impl->AnnotationDeclarationExpr(context, annotationDecl);
    std::cout << impl->AstNodeDumpJSONConst(context, expr) << std::endl;
    es2panda_AstNode **declProperties = impl->AnnotationDeclarationProperties(context, annotationDecl1, &propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, *declProperties) << std::endl;
    es2panda_AstNode **declPropertiesConst =
        impl->AnnotationDeclarationPropertiesConst(context, annotationDecl1, &propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, *declPropertiesConst) << std::endl;
    es2panda_AstNode **declPropertiesPtrConst =
        impl->AnnotationDeclarationPropertiesPtrConst(context, annotationDecl1, &propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, *declPropertiesPtrConst) << std::endl;
    AnnotationDeclaration(context, annotationDecl1, &propertiesLen);
    return true;
}

static bool AnnotationUsageIrHandle(es2panda_Context *context)
{
    es2panda_AstNode *annotationName = impl->CreateIdentifier1(context, const_cast<char *>("Test"));
    es2panda_AstNode *annotationUsage = impl->CreateAnnotationUsageIr(context, annotationName);
    std::cout << impl->AstNodeDumpJSONConst(context, annotationUsage) << std::endl;
    if (!impl->IsAnnotationUsage(annotationUsage)) {
        return false;
    }

    es2panda_AstNode *updateUsage = impl->UpdateAnnotationUsageIr(context, annotationUsage, annotationName);
    std::cout << impl->AstNodeDumpJSONConst(context, updateUsage) << std::endl;

    es2panda_AstNode *annotationName1 = impl->CreateIdentifier1(context, const_cast<char *>("RequestMapping"));
    es2panda_AstNode *key = impl->CreateIdentifier1(context, const_cast<char *>("path"));
    es2panda_AstNode *value = impl->CreateStringLiteral1(context, const_cast<char *>("/api"));
    es2panda_AstNode *property = impl->CreateProperty(context, key, value);
    es2panda_AstNode *properties[] = {property};
    size_t propertiesLen = sizeof(properties) / sizeof(properties[0]);
    es2panda_AstNode *annotationUsage1 =
        impl->CreateAnnotationUsageIr1(context, annotationName1, properties, propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, annotationUsage1) << std::endl;

    es2panda_AstNode *updateUsage1 =
        impl->UpdateAnnotationUsageIr1(context, annotationUsage, annotationName, properties, propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, updateUsage1) << std::endl;

    es2panda_AstNode *usageIrExpr = impl->AnnotationUsageIrExpr(context, annotationUsage1);
    std::cout << impl->AstNodeDumpJSONConst(context, usageIrExpr) << std::endl;
    es2panda_AstNode **usageIrProperties = impl->AnnotationUsageIrProperties(context, annotationUsage1, &propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, *usageIrProperties) << std::endl;
    es2panda_AstNode **usageIrPropertiesConst =
        impl->AnnotationUsageIrPropertiesConst(context, annotationUsage1, &propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, *usageIrPropertiesConst) << std::endl;
    es2panda_AstNode **usageIrPropertiesPtrConst =
        impl->AnnotationUsageIrPropertiesPtrConst(context, annotationUsage1, &propertiesLen);
    std::cout << impl->AstNodeDumpJSONConst(context, *usageIrPropertiesPtrConst) << std::endl;
    impl->AnnotationUsageIrSetProperties(context, annotationUsage1, properties, propertiesLen);
    impl->AnnotationUsageIrSetScope(context, annotationUsage1, nullptr);
    es2panda_AstNode *baseName = impl->AnnotationUsageIrGetBaseNameConst(context, annotationUsage1);
    std::cout << impl->AstNodeDumpJSONConst(context, baseName) << std::endl;
    return true;
}

static bool AnnotationHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }
    AnnotationDeclarationHandle(context);
    AnnotationUsageIrHandle(context);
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
    impl = GetImpl();
    std::cout << "LOAD SUCCESS" << std::endl;
    const char **args = const_cast<const char **>(&(argv[1]));
    std::cout << args << std::endl;
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromFile(config, argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!AnnotationHandle(context)) {
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    if (!AnnotationHandle(context)) {
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    if (!AnnotationHandle(context)) {
        return TEST_ERROR_CODE;
    }

    impl->DestroyConfig(config);
    return 0;
}
// NOLINTEND