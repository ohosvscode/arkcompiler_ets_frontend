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
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   ClassPropertyAnnotationsConst
 *   ClassPropertySetAnnotations
 *   ClassPropertySetTypeAnnotation
 *   ClassPropertyTypeAnnotationConst
 *   CreateCallExpression
 *   CreateClassProperty
 *   CreateConfig
 *   CreateContextFromString
 *   CreateDecorator
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart
 *   CreateIdentifier1
 *   CreateStringLiteral1
 *   DestroyConfig
 *   IsClassProperty
 *   UpdateClassProperty
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *classProperty = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
class A {
    public n: int;
}
)");

static void FindClassProperty(es2panda_AstNode *ast)
{
    if (g_impl->IsClassProperty(ast)) {
        classProperty = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindClassProperty);
}

/*
 *    Test CreateClassProperty Api
 *    "public n: int"
 *    is changed to
 *    "prop1: string = 'initValue'"
 */
es2panda_AstNode *TransformCreateClassProperty(es2panda_AstNode *ast)
{
    if (g_impl->IsClassProperty(ast)) {
        es2panda_AstNode *newKey = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("prop1"));
        es2panda_AstNode *newTypeName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *initValue = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("initValue"));
        es2panda_AstNode *typePart = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName, nullptr, nullptr);
        es2panda_AstNode *newType = g_impl->CreateETSTypeReference(g_ctx, typePart);
        es2panda_AstNode *newProp =
            g_impl->CreateClassProperty(g_ctx, newKey, initValue, newType, MODIFIER_FLAGS_PUBLIC, false);
        g_impl->AstNodeSetParent(g_ctx, newKey, newProp);
        g_impl->AstNodeSetParent(g_ctx, typePart, newProp);
        g_impl->AstNodeSetParent(g_ctx, initValue, newProp);
        g_impl->ClassPropertySetTypeAnnotation(g_ctx, ast, newTypeName);
        return newProp;
    }
    return ast;
}

/*
 *    Test UpdateClassProperty Api
 *    "public n: int"
 *    is changed to
 *    "prop2: string = 'initValue'"
 */
es2panda_AstNode *TransformUpdateClassProperty(es2panda_AstNode *ast)
{
    if (g_impl->IsClassProperty(ast)) {
        es2panda_AstNode *newKey = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("prop2"));
        es2panda_AstNode *newTypeName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *initValue = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("initValue"));
        es2panda_AstNode *typePart = g_impl->CreateETSTypeReferencePart(g_ctx, newTypeName, nullptr, nullptr);
        es2panda_AstNode *newType = g_impl->CreateETSTypeReference(g_ctx, typePart);

        es2panda_AstNode *decorator1 = g_impl->CreateDecorator(
            g_ctx,
            g_impl->CreateCallExpression(g_ctx, g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("SomeDecorator")),
                                         nullptr, 0, nullptr, false, false));
        es2panda_AstNode *annotationslist[1] = {decorator1};
        size_t annotationsCount = 1;
        bool isComputed = false;
        es2panda_AstNode *updated =
            g_impl->UpdateClassProperty(g_ctx, ast, newKey, initValue, newType, MODIFIER_FLAGS_PUBLIC, isComputed);

        g_impl->AstNodeSetParent(g_ctx, newKey, updated);
        g_impl->AstNodeSetParent(g_ctx, typePart, updated);
        g_impl->AstNodeSetParent(g_ctx, initValue, updated);
        g_impl->AstNodeSetParent(g_ctx, decorator1, updated);
        g_impl->ClassPropertySetTypeAnnotation(g_ctx, ast, newTypeName);
        g_impl->ClassPropertySetAnnotations(g_ctx, ast, annotationslist, annotationsCount);
        return updated;
    }
    return ast;
}

/*
 *    Test ClassPropertyApi
 */
static bool TestClassPropertyApi(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *typeAnnotationConst = g_impl->ClassPropertyTypeAnnotationConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, typeAnnotationConst), "string") == 0)) {
        std::cerr << "Fail to get typeAnnotationConst." << std::endl;
        return false;
    }
    size_t returnTypeLen = 0;
    es2panda_AstNode **annotationsConst = g_impl->ClassPropertyAnnotationsConst(context, ast, &returnTypeLen);
    if (annotationsConst == nullptr) {
        std::cerr << "Fail to get annotationsConst." << std::endl;
        return false;
    }
    return true;
}

static bool ClassPropertyHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindClassProperty);
    if (classProperty == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformCreateClassProperty,
                                                const_cast<char *>("TransformCreateClassProperty"));

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find(" prop1: string") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformUpdateClassProperty,
                                                const_cast<char *>("TransformUpdateClassProperty"));
    std::string str1(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str1.find(" prop2: string") == std::string::npos) {
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindClassProperty);
    if (!TestClassPropertyApi(context, classProperty)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ClassPropertyHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND