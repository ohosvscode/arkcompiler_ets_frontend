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
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or g_implied.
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
 *   AstNodeDumpEtsSrcConst
 *   AstNodeDumpJSONConst
 *   AstNodeIterateConst
 *   AstNodeScopeConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSFunctionTypeIr
 *   CreateETSParameterExpression
 *   CreateETSPrimitiveType
 *   CreateETSTypeType
 *   CreateETSTypeReferencePart
 *   CreateFunctionSignature
 *   CreateIdentifier1
 *   DestroyConfig
 *   ETSFunctionTypeIrFlags
 *   ETSFunctionTypeIrFunctionalInterface
 *   ETSFunctionTypeIrFunctionalInterfaceConst
 *   ETSFunctionTypeIrIsExtensionFunctionConst
 *   ETSFunctionTypeIrIsRethrowingConst
 *   ETSFunctionTypeIrIsThrowingConst
 *   ETSFunctionTypeIrParamsConst
 *   ETSFunctionTypeIrReturnType
 *   ETSFunctionTypeIrReturnTypeConst
 *   ETSFunctionTypeIrSetFunctionalInterface
 *   ETSFunctionTypeIrSetSet
 *   ETSFunctionTypeIrTypeParams
 *   ETSFunctionTypeIrTypeParamsConst
 *   ETSParameterExpressionSetTypeAnnotation
 *   IsETSFunctionType
 *   UpdateETSFunctionTypeIr
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *functionType = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
function main() {
    let x = (() => {}) as (b: number) => void;
}

)");

static void FindETSFunctionType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSFunctionType(ast)) {
        functionType = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSFunctionType);
}

/*
 *    Test ETSFunctionTypeApi
 */
static bool TestEtsETSFunctionTypeApi(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *typeParams = g_impl->ETSFunctionTypeIrTypeParams(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(typeParams)), "void") == 0)) {
        return false;
    }

    const es2panda_AstNode *typeParamsConst = g_impl->ETSFunctionTypeIrTypeParamsConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(typeParamsConst)),
                 "void") == 0)) {
        return false;
    }

    size_t returnTypeLen = 0;
    es2panda_AstNode **typeIrParamsConst = g_impl->ETSFunctionTypeIrParamsConst(context, ast, &returnTypeLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(typeIrParamsConst[0])),
                 "key: string") == 0)) {
        return false;
    }

    es2panda_AstNode *returnType = g_impl->ETSFunctionTypeIrReturnType(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, returnType), "return") == 0)) {
        return false;
    }

    const es2panda_AstNode *returnTypeConst = g_impl->ETSFunctionTypeIrReturnTypeConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(returnTypeConst)),
                 "return") == 0)) {
        return false;
    }

    return true;
}

/*
 *    Test ETSFunctionTypeApi
 */
static bool TestEtsETSFunctionTypeApi1(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *funcInterface = g_impl->CreateIdentifier1(context, const_cast<char *>("MyInterface"));
    g_impl->ETSFunctionTypeIrSetFunctionalInterface(context, ast, funcInterface);

    es2panda_AstNode *functionalInterface = g_impl->ETSFunctionTypeIrFunctionalInterface(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(functionalInterface)),
                 "MyInterface") == 0)) {
        return false;
    }
    const es2panda_AstNode *functionalInterfaceConst = g_impl->ETSFunctionTypeIrFunctionalInterfaceConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(functionalInterfaceConst)),
                 "MyInterface") == 0)) {
        return false;
    }

    Es2pandaScriptFunctionFlags flags = g_impl->ETSFunctionTypeIrFlags(context, ast);
    if (flags != SCRIPT_FUNCTION_FLAGS_NONE) {
        return false;
    }

    if (g_impl->ETSFunctionTypeIrIsThrowingConst(context, ast)) {
        return false;
    }

    if (g_impl->ETSFunctionTypeIrIsRethrowingConst(context, ast)) {
        return false;
    }

    if (g_impl->ETSFunctionTypeIrIsExtensionFunctionConst(context, ast)) {
        return false;
    }

    return true;
}

/*
 *    Test CreateETSFunctionTypeIr
 *    "( b: number) => void"
 *    is changed to
 *    "(key: string)void=> return"
 */
es2panda_AstNode *TransformCreateETSFunctionType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSFunctionType(ast)) {
        es2panda_AstNode *aIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("key"));
        es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart(
            g_ctx, g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string")), nullptr, nullptr);
        es2panda_AstNode *typeRef = g_impl->CreateETSTypeReference(g_ctx, part);
        es2panda_AstNode *param = g_impl->CreateETSParameterExpression(g_ctx, aIdentifier, false);
        g_impl->ETSParameterExpressionSetTypeAnnotation(g_ctx, param, typeRef);
        es2panda_AstNode *typeParams = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("void"));

        es2panda_AstNode *returnType = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("return"));
        es2panda_AstNode *params[] = {param};
        size_t paramsLen = sizeof(params) / sizeof(params[0]);

        es2panda_FunctionSignature *signature =
            g_impl->CreateFunctionSignature(g_ctx, typeParams, params, paramsLen, returnType, false);

        es2panda_AstNode *node = g_impl->CreateETSFunctionTypeIr(g_ctx, signature, SCRIPT_FUNCTION_FLAGS_NONE);

        if (auto scope = g_impl->AstNodeScopeConst(g_ctx, ast)) {
            g_impl->ETSFunctionTypeIrSetScope(g_ctx, node, scope);
        }

        g_impl->AstNodeSetParent(g_ctx, aIdentifier, node);
        g_impl->AstNodeSetParent(g_ctx, param, node);
        g_impl->AstNodeSetParent(g_ctx, returnType, node);

        return node;
    }
    return ast;
}

/*
 *    Test UpdateETSFunctionTypeIr
 *     "( b: number) => void"
 *    is changed to
 *    "(value: string) => void"
 */
es2panda_AstNode *TransformUpdateETSFunctionType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSFunctionType(ast)) {
        es2panda_AstNode *aIdentifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("value"));
        es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart(
            g_ctx, g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string")), nullptr, nullptr);
        es2panda_AstNode *typeRef = g_impl->CreateETSTypeReference(g_ctx, part);
        es2panda_AstNode *param = g_impl->CreateETSParameterExpression(g_ctx, aIdentifier, false);
        g_impl->ETSParameterExpressionSetTypeAnnotation(g_ctx, param, typeRef);

        es2panda_AstNode *returnType = g_impl->CreateETSPrimitiveType(g_ctx, PRIMITIVE_TYPE_VOID);
        es2panda_AstNode *params[] = {param};
        size_t paramsLen = sizeof(params) / sizeof(params[0]);
        es2panda_FunctionSignature *signature =
            g_impl->CreateFunctionSignature(g_ctx, nullptr, params, paramsLen, returnType, false);

        es2panda_AstNode *node = g_impl->UpdateETSFunctionTypeIr(g_ctx, ast, signature, SCRIPT_FUNCTION_FLAGS_NONE);

        if (auto scope = g_impl->AstNodeScopeConst(g_ctx, ast)) {
            g_impl->ETSFunctionTypeIrSetScope(g_ctx, node, scope);
        }

        g_impl->AstNodeSetParent(g_ctx, aIdentifier, node);
        g_impl->AstNodeSetParent(g_ctx, param, node);
        g_impl->AstNodeSetParent(g_ctx, returnType, node);

        return node;
    }
    return ast;
}

static bool EtsETSFunctionTypeHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSFunctionType);
    if (functionType == nullptr) {
        std::cerr << "Fail to find class property or target class." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateETSFunctionType,
                                                const_cast<char *>("TransformCreateETSFunctionType"));
    g_impl->AstNodeIterateConst(context, ast, FindETSFunctionType);
    if (!TestEtsETSFunctionTypeApi(context, functionType)) {
        return false;
    }

    if (!TestEtsETSFunctionTypeApi1(context, functionType)) {
        return false;
    }

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("key: string") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateETSFunctionType,
                                                const_cast<char *>("TransformUpdateETSFunctionType"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("value: string") == std::string::npos) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, EtsETSFunctionTypeHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND