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
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * AstNodeSetParent
 * AstNodeTransformChildrenRecursively
 * CreateConfig
 * CreateContextFromString
 * CreateETSNullTypeIr
 * CreateETSTypeReference
 * CreateETSTypeReferencePart
 * CreateETSUndefinedTypeIr
 * CreateIdentifier1
 * CreateTSArrayType
 * CreateTSTypeParameterInstantiation
 * DestroyConfig
 * IsETSNullType
 * IsETSUndefinedType
 * IsTSArrayType
 * IsTSTypeParameterInstantiation
 * TSTypeParameterInstantiationParamsConst
 * UpdateETSNullTypeIr
 * UpdateETSUndefinedTypeIr
 * UpdateTSArrayType
 * UpdateTSTypeParameterInstantiation
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *tstype = nullptr;
static es2panda_AstNode *undefinedType = nullptr;
static es2panda_AstNode *nullType = nullptr;
static es2panda_AstNode *tsArrayType = nullptr;
static es2panda_Context *g_ctx = nullptr;
static size_t n = 0;
static auto source = std::string(R"(
export type Foo = Record<string, string>;
function getText1(): string | undefined {
  return 'bar';
}
let s1: string | null = null;
let a: string[] | null
class C {
counter: number
counter1(): number {
return this.counter
    }
}
)");

static void FindTSTypeParameterInstantiation(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeParameterInstantiation(ast)) {
        tstype = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeParameterInstantiation);
}

static void FindETSUndefinedType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSUndefinedType(ast)) {
        undefinedType = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSUndefinedType);
}

static void FindETSNullType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNullType(ast)) {
        nullType = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSNullType);
}

static void FindTSArrayType(es2panda_AstNode *ast)
{
    if (g_impl->IsTSArrayType(ast)) {
        tsArrayType = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSArrayType);
}

/*
 * Test CreateETSUndefinedTypeIr Api
 */
es2panda_AstNode *TransformCreateETSUndefinedType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSUndefinedType(ast)) {
        es2panda_AstNode *node = g_impl->CreateETSUndefinedTypeIr(g_ctx);
        return node;
    }
    return ast;
}

/*
 * Test UpdateETSUndefinedTypeIr Api
 */
es2panda_AstNode *TransformUpdateETSUndefinedType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSUndefinedType(ast)) {
        es2panda_AstNode *node = g_impl->UpdateETSUndefinedTypeIr(g_ctx, ast);
        return node;
    }
    return ast;
}

/*
 * Test CreateETSUndefinedTypeIr Api
 */
es2panda_AstNode *TransformCreateETSNullType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNullType(ast)) {
        es2panda_AstNode *node = g_impl->CreateETSNullTypeIr(g_ctx);
        return node;
    }
    return ast;
}

/*
 * Test UpdateETSUndefinedTypeIr Api
 */
es2panda_AstNode *TransformUpdateETSNullType(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNullType(ast)) {
        es2panda_AstNode *node = g_impl->UpdateETSNullTypeIr(g_ctx, ast);
        return node;
    }
    return ast;
}

/*
 * Test CreateTSTypeParameterInstantiation Api
 * "export type Foo = Record<string,string>;"
 * is changed to
 * "export type Foo = Record<number,undefined>;"
 */
es2panda_AstNode *TransformCreateTSTypeParameterInstantiation(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeParameterInstantiation(ast)) {
        es2panda_AstNode *newTypeName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *typePart = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName, nullptr, nullptr);
        es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, typePart);
        es2panda_AstNode *newTypeName1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("undefined"));
        es2panda_AstNode *typePart1 = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName1, nullptr, nullptr);
        es2panda_AstNode *reference1 = g_impl->CreateETSTypeReference(g_ctx, typePart1);
        es2panda_AstNode *params[2] = {reference, reference1};
        size_t paramsCount = sizeof(params) / sizeof(params[0]);
        es2panda_AstNode *tsType = g_impl->CreateTSTypeParameterInstantiation(g_ctx, params, paramsCount);
        g_impl->AstNodeSetParent(g_ctx, newTypeName, reference);
        g_impl->AstNodeSetParent(g_ctx, typePart, reference);
        g_impl->AstNodeSetParent(g_ctx, newTypeName1, reference1);
        g_impl->AstNodeSetParent(g_ctx, typePart1, reference1);
        g_impl->AstNodeSetParent(g_ctx, params[0], tsType);
        g_impl->AstNodeSetParent(g_ctx, params[1], tsType);
        return tsType;
    }
    return ast;
}

/*
 * Test UpdateTSTypeParameterInstantiation Api
 * "export type Foo = Record<string,string>;"
 * is changed to
 * "export type Foo = Record<number,string>;"
 */
es2panda_AstNode *TransformUpdateTSTypeParameterInstantiation(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeParameterInstantiation(ast)) {
        es2panda_AstNode *newTypeName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *typePart = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName, nullptr, nullptr);
        es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, typePart);
        es2panda_AstNode *newTypeName1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *typePart1 = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName1, nullptr, nullptr);
        es2panda_AstNode *reference1 = g_impl->CreateETSTypeReference(g_ctx, typePart1);
        es2panda_AstNode *params[2] = {reference, reference1};
        size_t paramsCount = sizeof(params) / sizeof(params[0]);
        es2panda_AstNode *tsType = g_impl->UpdateTSTypeParameterInstantiation(g_ctx, ast, params, paramsCount);
        g_impl->AstNodeSetParent(g_ctx, newTypeName, reference);
        g_impl->AstNodeSetParent(g_ctx, typePart, reference);
        g_impl->AstNodeSetParent(g_ctx, newTypeName1, reference1);
        g_impl->AstNodeSetParent(g_ctx, typePart1, reference1);
        g_impl->AstNodeSetParent(g_ctx, params[0], tsType);
        g_impl->AstNodeSetParent(g_ctx, params[1], tsType);
        return tsType;
    }
    return ast;
}

/*
 * Test CreateTSArrayType Api
 * "let a: string[] | null"
 * is changed to
 * "let a: number[] | null"
 */
es2panda_AstNode *TransformCreateTSArrayType(es2panda_AstNode *ast)
{
    if (g_impl->IsTSArrayType(ast)) {
        es2panda_AstNode *name = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart(g_ctx, name, nullptr, nullptr);
        es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, part);
        es2panda_AstNode *node = g_impl->CreateTSArrayType(g_ctx, reference);
        g_impl->AstNodeSetParent(g_ctx, name, reference);
        g_impl->AstNodeSetParent(g_ctx, part, reference);
        g_impl->AstNodeSetParent(g_ctx, reference, node);
        return node;
    }
    return ast;
}

/*
 * Test UpdateETSUndefinedTypeIr Api
 * "let a: string[] | null"
 * is changed to
 * "let a: number[] | null"
 */
es2panda_AstNode *TransformUpdateTSArrayType(es2panda_AstNode *ast)
{
    if (g_impl->IsTSArrayType(ast)) {
        es2panda_AstNode *name = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart(g_ctx, name, nullptr, nullptr);
        es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, part);
        es2panda_AstNode *node = g_impl->UpdateTSArrayType(g_ctx, ast, reference);
        g_impl->AstNodeSetParent(g_ctx, name, reference);
        g_impl->AstNodeSetParent(g_ctx, part, reference);
        g_impl->AstNodeSetParent(g_ctx, reference, node);
        return node;
    }
    return ast;
}

/*
 * Test ETSUndefinedType Api
 */
static bool ETSUndefinedTypeHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSUndefinedType);
    if (undefinedType == nullptr) {
        std::cerr << "Fail to find ETSUndefinedType." << std::endl;
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateETSUndefinedType,
                                                const_cast<char *>("TransformCreateETSUndefinedType"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("undefined") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateETSUndefinedType,
                                                const_cast<char *>("TransformUpdateETSUndefinedType"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("undefined") == std::string::npos) {
        return false;
    }
    return true;
}

/*
 * Test ETSNullType Api
 */
static bool ETSNullTypeHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSNullType);
    if (nullType == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateETSNullType,
                                                const_cast<char *>("TransformCreateETSNullType"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("null") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateETSNullType,
                                                const_cast<char *>("TransformUpdateETSNullType"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("null") == std::string::npos) {
        return false;
    }
    return true;
}

/*
 * Test TSArrayType Api
 */
static bool TSArrayTypeHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSArrayType);
    if (tsArrayType == nullptr) {
        std::cerr << "Fail to find TSArrayType." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateTSArrayType,
                                                const_cast<char *>("TransformCreateTSArrayType"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("number") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateTSArrayType,
                                                const_cast<char *>("TransformUpdateTSArrayType"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("number") == std::string::npos) {
        return false;
    }
    return true;
}

/*
 * Test TSTypeParameterInstantiation Api
 */
static bool TSTypeParameterInstantiationHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindTSTypeParameterInstantiation);
    if (tstype == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateTSTypeParameterInstantiation,
                                                const_cast<char *>("TransformCreateTSTypeParameterInstantiation"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("number, undefined") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateTSTypeParameterInstantiation,
                                                const_cast<char *>("TransformUpdateTSTypeParameterInstantiation"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find("number, string") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindTSTypeParameterInstantiation);
    es2panda_AstNode **params = g_impl->TSTypeParameterInstantiationParamsConst(g_ctx, tstype, &n);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, params[0]), "number") == 0)) {
        return false;
    }

    if (!ETSUndefinedTypeHandle(context, ast)) {
        return false;
    }

    if (!ETSNullTypeHandle(context, ast)) {
        return false;
    }

    if (!TSArrayTypeHandle(context, ast)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, TSTypeParameterInstantiationHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND