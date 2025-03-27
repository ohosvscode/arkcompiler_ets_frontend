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
 *   CreateConfig
 *   CreateContextFromString
 *   CreateNumberLiteral
 *   CreateProperty
 *   CreateProperty1
 *   DestroyConfig
 *   IsProperty
 *   PropertyConvertibleToPatternProperty
 *   PropertyIsAccessorConst
 *   PropertyIsAccessorKind
 *   PropertyIsComputedConst
 *   PropertyIsMethodConst
 *   PropertyIsShorthandConst
 *   PropertyKey
 *   PropertyKeyConst
 *   PropertyKindConst
 *   PropertyValidateExpression
 *   PropertyValue
 *   PropertyValueConst
 *   UpdateProperty
 *   UpdateProperty1
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *property = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
interface MyObj {
    prop: number;
}

let obj: MyObj = {
    prop: 123
};
)");

static void FindProperty(es2panda_AstNode *ast)
{
    if (g_impl->IsProperty(ast)) {
        property = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindProperty);
}

/*
 *   Test Property Api
 */
static bool TestPropertyApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    es2panda_AstNode *key = g_impl->PropertyKey(context, classInstance);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, key), "prop") == 0)) {
        return false;
    }
    const es2panda_AstNode *keyConst = g_impl->PropertyKeyConst(context, classInstance);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(keyConst)), "prop") == 0)) {
        return false;
    }

    const es2panda_AstNode *valueConst = g_impl->PropertyValueConst(context, classInstance);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(valueConst)), "827") == 0)) {
        return false;
    }
    es2panda_AstNode *value = g_impl->PropertyValue(context, classInstance);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, value), "827") == 0)) {
        return false;
    }
    Es2pandaPropertyKind kind = g_impl->PropertyKindConst(context, classInstance);
    if (kind != PROPERTY_KIND_SET) {
        return false;
    }
    if (g_impl->PropertyIsMethodConst(context, classInstance)) {
        return false;
    }

    if (g_impl->PropertyIsShorthandConst(context, classInstance)) {
        return false;
    }
    if (g_impl->PropertyIsComputedConst(context, classInstance)) {
        return false;
    }
    if (!g_impl->PropertyIsAccessorConst(context, classInstance)) {
        return false;
    }
    if (!g_impl->PropertyIsAccessorKind(context, classInstance, PROPERTY_KIND_SET)) {
        return false;
    }
    if (g_impl->PropertyConvertibleToPatternProperty(context, classInstance)) {
        return false;
    }
    es2panda_ValidationInfo *validationInfo = g_impl->PropertyValidateExpression(context, classInstance);
    if (validationInfo == nullptr) {
        return false;
    }
    return true;
}

/*
 *    "let obj: MyObj = {prop: 123}"
 *    is changed to
 *    "let obj: MyObj = {prop: 456}"
 */
es2panda_AstNode *TransformProperty(es2panda_AstNode *ast)
{
    if (g_impl->IsProperty(ast)) {
        auto *oldKey = g_impl->PropertyKey(g_ctx, property);
        es2panda_AstNode *newValue = g_impl->CreateNumberLiteral(g_ctx, 456);
        es2panda_AstNode *newValue1 = g_impl->CreateNumberLiteral(g_ctx, 789);
        es2panda_AstNode *propertyNode = g_impl->CreateProperty(g_ctx, oldKey, newValue);
        g_impl->AstNodeSetParent(g_ctx, newValue1, propertyNode);
        g_impl->AstNodeSetParent(g_ctx, newValue1, propertyNode);

        es2panda_AstNode *updated = g_impl->UpdateProperty(g_ctx, propertyNode, oldKey, newValue1);
        return updated;
    }
    return ast;
}

/*
 *    "let obj: MyObj = {prop: 456}"
 *    is changed to
 *    "let obj: MyObj = {prop: 827}"
 */
es2panda_AstNode *TransformProperty1(es2panda_AstNode *ast)
{
    if (g_impl->IsProperty(ast)) {
        auto *oldKey = g_impl->PropertyKey(g_ctx, property);
        es2panda_AstNode *newValue = g_impl->CreateNumberLiteral(g_ctx, 456);
        es2panda_AstNode *newValue1 = g_impl->CreateNumberLiteral(g_ctx, 827);
        es2panda_AstNode *propertyNode =
            g_impl->CreateProperty1(g_ctx, PROPERTY_KIND_INIT, oldKey, newValue, false, false);
        g_impl->AstNodeSetParent(g_ctx, newValue1, propertyNode);
        g_impl->AstNodeSetParent(g_ctx, newValue1, propertyNode);

        es2panda_AstNode *updated =
            g_impl->UpdateProperty1(g_ctx, propertyNode, PROPERTY_KIND_SET, oldKey, newValue1, false, false);
        return updated;
    }
    return ast;
}

/*
 *   Test Property Api
 */
static bool PropertyHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindProperty);
    if (property == nullptr) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformProperty, const_cast<char *>("transformProperty"));
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("789") == std::string::npos) {
        return false;
    }
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, ast, TransformProperty1,
                                                const_cast<char *>("transformProperty1"));
    g_impl->AstNodeIterateConst(context, ast, FindProperty);
    if (!TestPropertyApi(context, property)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, PropertyHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND