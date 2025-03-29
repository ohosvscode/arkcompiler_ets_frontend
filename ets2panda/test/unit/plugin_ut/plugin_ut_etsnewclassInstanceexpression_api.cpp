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
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSNewClassInstanceExpression
 *   CreateETSNewClassInstanceExpression1
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart
 *   CreateFunctionSignature
 *   CreateIdentifier1
 *   CreateNumberLiteral
 *   CreateNumberType
 *   DestroyConfig
 *   ETSNewClassInstanceExpressionAddToArgumentsFront
 *   ETSNewClassInstanceExpressionGetArguments
 *   ETSNewClassInstanceExpressionGetArgumentsConst
 *   ETSNewClassInstanceExpressionGetSignatureConst
 *   ETSNewClassInstanceExpressionGetTypeRefConst
 *   ETSNewClassInstanceExpressionSetArguments
 *   ETSNewClassInstanceExpressionSetSignature
 *   ETSNewClassInstanceExpressionTypeIsAllowedForInstantiation
 *   IsETSNewClassInstanceExpression
 *   UpdateETSNewClassInstanceExpression
 *   UpdateETSNewClassInstanceExpression1
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *newpression = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
class A {
    constructor(data: number) {}
}

function fn<T>(x:T) {}

function main() : void {
  let a = new A();

  fn<A>(a);
}
)");

static void FindETSNewClassInstanceExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewClassInstanceExpression(ast)) {
        newpression = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSNewClassInstanceExpression);
}

/*
 *    Test ETSNewClassInstanceExpressionApi
 */
static bool TestETSNewClassInstanceExpressionApi(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *actualTypeRef = g_impl->ETSNewClassInstanceExpressionGetTypeRefConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, actualTypeRef), "A") == 0)) {
        return false;
    }

    size_t paramsLen = 0;
    es2panda_FunctionSignature *signature =
        g_impl->CreateFunctionSignature(context, nullptr, nullptr, paramsLen, nullptr, false);

    es2panda_Signature *signature1 = reinterpret_cast<es2panda_Signature *>(signature);

    g_impl->ETSNewClassInstanceExpressionSetSignature(context, ast, signature1);
    es2panda_Signature *signature2 = g_impl->ETSNewClassInstanceExpressionGetSignatureConst(context, ast);
    if (signature1 != signature2) {
        return false;
    }

    size_t returnTypeLen = 0;
    es2panda_AstNode **args = g_impl->ETSNewClassInstanceExpressionGetArguments(g_ctx, ast, &returnTypeLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, args[0]), "4") == 0)) {
        return false;
    }

    es2panda_Type *numberType = g_impl->CreateNumberType(context);
    if (!g_impl->ETSNewClassInstanceExpressionTypeIsAllowedForInstantiation(context, ast, numberType)) {
        return false;
    }

    return true;
}

/*
 *    Test CreateETSNewClassInstanceExpression
 *    "new A()"
 *    is changed to
 *    "new A(1)"
 */
es2panda_AstNode *TransformCreateETSNewClassInstanceExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewClassInstanceExpression(ast)) {
        es2panda_AstNode *value = g_impl->CreateNumberLiteral(g_ctx, 1);
        es2panda_AstNode **args =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        args[0] = value;
        es2panda_AstNode *type_identifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("A"));
        es2panda_AstNode *type_ref_part = g_impl->CreateETSTypeReferencePart(g_ctx, type_identifier, nullptr, nullptr);
        es2panda_AstNode *typeReference = g_impl->CreateETSTypeReference(g_ctx, type_ref_part);
        es2panda_AstNode *instance = g_impl->CreateETSNewClassInstanceExpression(g_ctx, typeReference, args, 1);
        g_impl->AstNodeSetParent(g_ctx, type_identifier, type_ref_part);
        g_impl->AstNodeSetParent(g_ctx, type_ref_part, typeReference);
        g_impl->AstNodeSetParent(g_ctx, value, instance);
        g_impl->AstNodeSetParent(g_ctx, typeReference, instance);

        return instance;
    }
    return ast;
}

/*
 *    Test CreateETSNewClassInstanceExpression1
 *    "new A()"
 *    is changed to
 *    "new A(2)"
 */
es2panda_AstNode *TransformCreateETSNewClassInstanceExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewClassInstanceExpression(ast)) {
        es2panda_AstNode *new_value = g_impl->CreateNumberLiteral(g_ctx, 2);
        size_t args_len = 0;
        es2panda_AstNode **old_args = g_impl->ETSNewClassInstanceExpressionGetArgumentsConst(g_ctx, ast, &args_len);
        old_args[0] = new_value;

        es2panda_AstNode *instance = g_impl->CreateETSNewClassInstanceExpression1(g_ctx, ast);
        es2panda_AstNode *expr = g_impl->CreateNumberLiteral(g_ctx, 4);
        g_impl->ETSNewClassInstanceExpressionAddToArgumentsFront(g_ctx, ast, expr);
        g_impl->ETSNewClassInstanceExpressionSetArguments(g_ctx, instance, old_args, args_len);
        g_impl->AstNodeSetParent(g_ctx, new_value, instance);

        return instance;
    }
    return ast;
}

/*
 *    Test UpdateETSNewClassInstanceExpression
 *    "new A()"
 *    is changed to
 *    "new A(3)"
 */
es2panda_AstNode *TransformUpdateETSNewClassInstanceExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewClassInstanceExpression(ast)) {
        es2panda_AstNode *value = g_impl->CreateNumberLiteral(g_ctx, 3);
        es2panda_AstNode **args =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        args[0] = value;

        es2panda_AstNode *type_identifier = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("A"));
        es2panda_AstNode *type_ref_part = g_impl->CreateETSTypeReferencePart(g_ctx, type_identifier, nullptr, nullptr);
        es2panda_AstNode *typeReference = g_impl->CreateETSTypeReference(g_ctx, type_ref_part);

        es2panda_AstNode *instance = g_impl->UpdateETSNewClassInstanceExpression(g_ctx, ast, typeReference, args, 1);

        g_impl->AstNodeSetParent(g_ctx, type_identifier, type_ref_part);
        g_impl->AstNodeSetParent(g_ctx, type_ref_part, typeReference);
        g_impl->AstNodeSetParent(g_ctx, value, instance);
        g_impl->AstNodeSetParent(g_ctx, typeReference, instance);

        return instance;
    }
    return ast;
}

/*
 *    Test UpdateETSNewClassInstanceExpression1
 *    "new A()"
 *    is changed to
 *    "new A(4)"
 */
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
 *    Test ETSNewClassInstanceExpression
 */
static bool ETSNewClassInstanceExpressionHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSNewClassInstanceExpression);
    if (newpression == nullptr) {
        std::cerr << "Fail to find class property or target class." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateETSNewClassInstanceExpression,
                                                const_cast<char *>("TransformCreateETSNewClassInstanceExpression"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("new A(1)") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateETSNewClassInstanceExpression1,
                                                const_cast<char *>("TransformCreateETSNewClassInstanceExpression1"));

    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("new A(2)") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateETSNewClassInstanceExpression,
                                                const_cast<char *>("TransformUpdateETSNewClassInstanceExpression"));
    std::string str2(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str2.find("new A(3)") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateETSNewClassInstanceExpression1,
                                                const_cast<char *>("TransformUpdateETSNewClassInstanceExpression1"));
    std::string str3(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str3.find("new A(4)") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindETSNewClassInstanceExpression);
    if (!TestETSNewClassInstanceExpressionApi(context, newpression)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ETSNewClassInstanceExpressionHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// // NOLINTEND