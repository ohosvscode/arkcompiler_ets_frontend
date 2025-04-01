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
 *   AstNodeDumpEtsSrcConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   BlockStatementSetStatements
 *   BlockStatementStatements
 *   ContextProgram
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSParameterExpression
 *   CreateETSParameterExpression1
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart
 *   CreateIdentifier1
 *   CreateLocalVariable1
 *   CreateNumberLiteral
 *   DestroyConfig
 *   ETSParameterExpressionAnnotations
 *   ETSParameterExpressionAnnotationsConst
 *   ETSParameterExpressionGetRequiredParamsConst
 *   ETSParameterExpressionIdent
 *   ETSParameterExpressionIdentConst
 *   ETSParameterExpressionInitializer
 *   ETSParameterExpressionInitializerConst
 *   ETSParameterExpressionIsOptionalConst
 *   ETSParameterExpressionIsRestParameterConst
 *   ETSParameterExpressionLexerSavedConst
 *   ETSParameterExpressionNameConst
 *   ETSParameterExpressionRestParameter
 *   ETSParameterExpressionRestParameterConst
 *   ETSParameterExpressionSetAnnotations
 *   ETSParameterExpressionSetIdent
 *   ETSParameterExpressionSetInitializer
 *   ETSParameterExpressionSetLexerSaved
 *   ETSParameterExpressionSetOptional
 *   ETSParameterExpressionSetRequiredParams
 *   ETSParameterExpressionSetTypeAnnotation
 *   ETSParameterExpressionSetVariable
 *   ETSParameterExpressionTypeAnnotation
 *   ETSParameterExpressionTypeAnnotationConst
 *   ETSParameterExpressionVariableConst
 *   IsETSParameterExpression
 *   UpdateETSParameterExpression
 *   UpdateETSParameterExpression1
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *parameter = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
declare function baz(y?: number) : void

function main() {
}
)");

static void FindETSParameterExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSParameterExpression(ast)) {
        parameter = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSParameterExpression);
}

/*
 *    TestETSParameterExpression API
 */
static bool TestETSParameterExpression(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *id = g_impl->ETSParameterExpressionIdent(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, id), "param1") == 0)) {
        return false;
    }
    const es2panda_AstNode *idConst = g_impl->ETSParameterExpressionIdentConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(idConst)), "param1") == 0)) {
        return false;
    }

    es2panda_AstNode *restParameter = g_impl->ETSParameterExpressionRestParameter(context, ast);
    if (restParameter != nullptr) {
        std::cout << "restParameter is nullptr" << std::endl;
        return false;
    }

    const es2panda_AstNode *restParameterConst = g_impl->ETSParameterExpressionRestParameterConst(context, ast);
    if (restParameterConst != nullptr) {
        std::cout << "restParameter is nullptr" << std::endl;
        return false;
    }

    es2panda_AstNode *initExpr = g_impl->ETSParameterExpressionInitializer(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(initExpr)), "42") == 0)) {
        return false;
    }

    const es2panda_AstNode *initExprConst = g_impl->ETSParameterExpressionInitializerConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(initExprConst)), "42") == 0)) {
        return false;
    }

    char *savedStr = strdup("lexer_saved");
    g_impl->ETSParameterExpressionSetLexerSaved(context, ast, savedStr);

    char *savedStrConst = g_impl->ETSParameterExpressionLexerSavedConst(context, ast);
    if (savedStrConst == nullptr) {
        free(savedStr);
        return false;
    }
    free(savedStr);
    return true;
}

/*
 *    TestETSParameterExpression API
 */
static bool TestETSParameterExpression1(es2panda_Context *context, es2panda_AstNode *ast)
{
    Es2pandaVariableFlags flags = 0U;
    es2panda_Variable *vars = g_impl->CreateLocalVariable1(context, flags);

    g_impl->ETSParameterExpressionSetVariable(context, ast, vars);

    es2panda_Variable *var = g_impl->ETSParameterExpressionVariableConst(context, ast);
    if (var == nullptr) {
        return false;
    }

    es2panda_AstNode *typeAnnotation = g_impl->ETSParameterExpressionTypeAnnotation(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(typeAnnotation)),
                 "string") == 0)) {
        return false;
    }

    const es2panda_AstNode *typeAnnotationConst = g_impl->ETSParameterExpressionTypeAnnotationConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(typeAnnotationConst)),
                 "string") == 0)) {
        return false;
    }

    if (g_impl->ETSParameterExpressionIsRestParameterConst(context, ast)) {
        return false;
    }

    size_t value = 2;
    g_impl->ETSParameterExpressionSetRequiredParams(context, ast, value);
    size_t requiredParams = g_impl->ETSParameterExpressionGetRequiredParamsConst(context, ast);
    if (requiredParams != value) {
        return false;
    }

    const char *name = g_impl->ETSParameterExpressionNameConst(context, ast);
    if (name == nullptr) {
        return false;
    }

    es2panda_AstNode *ident = g_impl->CreateIdentifier1(context, const_cast<char *>("ident"));
    g_impl->ETSParameterExpressionSetIdent(context, ast, ident);

    if (!g_impl->ETSParameterExpressionIsOptionalConst(context, ast)) {
        return false;
    }

    return true;
}

/*
 *    TestETSParameterExpression API
 */
static bool TestETSParameterExpression2(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode **annotations = new es2panda_AstNode *[2];
    annotations[0] = g_impl->CreateIdentifier1(context, const_cast<char *>("anno1"));
    annotations[1] = g_impl->CreateIdentifier1(context, const_cast<char *>("anno2"));
    size_t annotationsLen = 2;
    g_impl->ETSParameterExpressionSetAnnotations(context, ast, annotations, annotationsLen);
    es2panda_AstNode **Annotations = g_impl->ETSParameterExpressionAnnotations(context, ast, &annotationsLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(Annotations[0])),
                 "anno1") == 0)) {
        delete[] annotations;
        return false;
    }

    es2panda_AstNode **AnnotationsConst = g_impl->ETSParameterExpressionAnnotationsConst(context, ast, &annotationsLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(AnnotationsConst[0])),
                 "anno1") == 0)) {
        delete[] annotations;
        return false;
    }

    delete[] annotations;
    return true;
}

/*
 *    Test CreateEtsParameterExpression API
 *    " y?: number"
 *    is changed to
 *    "z?: string"
 */
es2panda_AstNode *TransformCreateEtsParameterExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSParameterExpression(ast)) {
        es2panda_AstNode *newTypeName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *typePart = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName, nullptr, nullptr);
        es2panda_AstNode *newType = g_impl->CreateETSTypeReference(g_ctx, typePart);

        es2panda_AstNode *nameNode = g_impl->CreateETSParameterExpression(
            g_ctx, g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("z")), true);
        g_impl->ETSParameterExpressionSetTypeAnnotation(g_ctx, nameNode, newType);
        g_impl->AstNodeSetParent(g_ctx, newTypeName, typePart);
        g_impl->AstNodeSetParent(g_ctx, typePart, newType);
        g_impl->AstNodeSetParent(g_ctx, typePart, nameNode);

        return nameNode;
    }
    return ast;
}

/*
 *    Test CreateEtsParameterExpression1 API
 *    " y?: number"
 *    is changed to
 *    "param1: string"
 */
es2panda_AstNode *TransformCreateEtsParameterExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsETSParameterExpression(ast)) {
        es2panda_AstNode *newTypeName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *typePart = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName, nullptr, nullptr);
        es2panda_AstNode *newType = g_impl->CreateETSTypeReference(g_ctx, typePart);
        es2panda_AstNode *identOrSpread1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("param1"));
        es2panda_AstNode *initializer = g_impl->CreateNumberLiteral(g_ctx, 42);

        es2panda_AstNode *nameNode = g_impl->CreateETSParameterExpression1(g_ctx, identOrSpread1, initializer);
        g_impl->ETSParameterExpressionSetTypeAnnotation(g_ctx, nameNode, newType);
        g_impl->ETSParameterExpressionSetInitializer(g_ctx, nameNode, initializer);
        g_impl->AstNodeSetParent(g_ctx, newTypeName, typePart);
        g_impl->AstNodeSetParent(g_ctx, typePart, newType);
        g_impl->AstNodeSetParent(g_ctx, typePart, nameNode);

        return nameNode;
    }
    return ast;
}

/*
 *    Test UpdateETSParameterExpression API
 *    " y?: number"
 *    is changed to
 *    "m: number"
 */
es2panda_AstNode *TransformUPsParameterExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSParameterExpression(ast)) {
        es2panda_AstNode *newTypeName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *typePart = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName, nullptr, nullptr);
        es2panda_AstNode *newType = g_impl->CreateETSTypeReference(g_ctx, typePart);

        es2panda_AstNode *nameNode = g_impl->UpdateETSParameterExpression(
            g_ctx, ast, g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("m")), true);
        g_impl->ETSParameterExpressionSetTypeAnnotation(g_ctx, nameNode, newType);
        g_impl->AstNodeSetParent(g_ctx, newTypeName, typePart);
        g_impl->AstNodeSetParent(g_ctx, typePart, newType);
        g_impl->AstNodeSetParent(g_ctx, typePart, nameNode);

        return nameNode;
    }
    return ast;
}

/*
 *    Test UpdateETSParameterExpression API
 *    " y?: number"
 *    is changed to
 *    "param2: number "
 */
es2panda_AstNode *TransformUPsParameterExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsETSParameterExpression(ast)) {
        es2panda_AstNode *newTypeName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *typePart = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName, nullptr, nullptr);
        es2panda_AstNode *newType = g_impl->CreateETSTypeReference(g_ctx, typePart);
        es2panda_AstNode *identOrSpread1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("param2"));

        es2panda_AstNode *nameNode = g_impl->UpdateETSParameterExpression1(g_ctx, ast, identOrSpread1, nullptr);
        g_impl->ETSParameterExpressionSetOptional(g_ctx, nameNode, false);
        g_impl->ETSParameterExpressionSetTypeAnnotation(g_ctx, nameNode, newType);
        g_impl->AstNodeSetParent(g_ctx, newTypeName, typePart);
        g_impl->AstNodeSetParent(g_ctx, typePart, newType);
        g_impl->AstNodeSetParent(g_ctx, newType, nameNode);

        return nameNode;
    }
    return ast;
}

static bool EtsParameterExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSParameterExpression);
    if (parameter == nullptr) {
        std::cerr << "Fail to find class property or target class." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateEtsParameterExpression,
                                                const_cast<char *>("TransformCreateEtsParameterExpression"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("z?: string") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateEtsParameterExpression1,
                                                const_cast<char *>("TransformCreateEtsParameterExpression1"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("param1: string = 42") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindETSParameterExpression);
    if (!TestETSParameterExpression(context, parameter)) {
        return false;
    }

    if (!TestETSParameterExpression1(context, parameter)) {
        return false;
    }

    if (!TestETSParameterExpression2(context, parameter)) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUPsParameterExpression,
                                                const_cast<char *>("TransformUPsParameterExpression"));

    std::string str2(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str2.find("m?: number") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUPsParameterExpression1,
                                                const_cast<char *>("TransformUPsParameterExpression1"));
    std::string str3(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str3.find("param2: number") == std::string::npos) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, EtsParameterExpressionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
