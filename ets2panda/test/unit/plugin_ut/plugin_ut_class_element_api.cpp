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
 *   AstNodeAsClassElement
 *   AstNodeAsClassElementConst
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   ClassDeclarationDefinition
 *   ClassDefinitionBody
 *   ClassDefinitionIdent
 *   ClassElementAddDecorator
 *   ClassElementDecoratorsConst
 *   ClassElementId
 *   ClassElementIsComputedConst
 *   ClassElementIsPrivateElementConst
 *   ClassElementKey
 *   ClassElementSetValue
 *   ClassElementToPrivateFieldKindConst
 *   ClassElementValue
 *   CreateConfig
 *   CreateContextFromString
 *   CreateDecorator
 *   CreateNumberLiteral
 *   DestroyConfig
 *   IdentifierName
 *   IdentifierSetPrivate
 *   IsBinaryExpression
 *   IsClassDeclaration
 */

static std::string source = R"(
class A {
    x: int = 10;
    bar() {}
}
1 + 2;
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *expr = nullptr;
static es2panda_AstNode *classDecl = nullptr;
static es2panda_Context *g_ctx = nullptr;

static void FindClass(es2panda_AstNode *ast)
{
    if (!g_impl->IsClassDeclaration(ast)) {
        return;
    }
    es2panda_AstNode *definition = g_impl->ClassDeclarationDefinition(g_ctx, ast);
    if (definition == nullptr) {
        return;
    }
    es2panda_AstNode *identifier = g_impl->ClassDefinitionIdent(g_ctx, definition);
    if (identifier == nullptr) {
        return;
    }
    if (strcmp(g_impl->IdentifierName(g_ctx, identifier), "A") == 0) {
        classDecl = ast;
    }
}

static void FindBinaryExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsBinaryExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindBinaryExpression);
        return;
    }
    expr = ast;
}

static bool SetAndGetClassElementValue(es2panda_Context *context, es2panda_AstNode *ast, es2panda_AstNode *method)
{
    es2panda_AstNode *key = g_impl->ClassElementKey(context, method);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, key), "x") == 0)) {
        return false;
    }
    es2panda_AstNode *val = g_impl->CreateNumberLiteral(context, 5);
    g_impl->ClassElementSetValue(context, method, val);
    es2panda_AstNode *value = g_impl->ClassElementValue(context, method);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, value), "5") == 0)) {
        return false;
    }
    g_impl->IdentifierSetPrivate(context, key, true);
    if (!g_impl->ClassElementIsPrivateElementConst(context, method)) {
        return false;
    }
    if (g_impl->ClassElementIsComputedConst(context, method)) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindBinaryExpression);
    es2panda_AstNode *decorator = g_impl->CreateDecorator(context, expr);
    g_impl->ClassElementAddDecorator(context, method, decorator);
    size_t decoratorLen = 0;
    es2panda_AstNode **decorators = g_impl->ClassElementDecoratorsConst(context, method, &decoratorLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, decorators[0]), "Decorator") == 0)) {
        return false;
    }
    Es2pandaPrivateFieldKind privateFieldKind = g_impl->ClassElementToPrivateFieldKindConst(context, method, true);
    if (privateFieldKind != PRIVATE_FIELD_KIND_STATIC_FIELD) {
        return false;
    }
    es2panda_AstNode *id = g_impl->ClassElementId(context, method);
    if (!(strcmp(g_impl->IdentifierName(context, id), "x") == 0)) {
        return false;
    }
    g_impl->AstNodeAsClassElement(context, method);
    g_impl->AstNodeAsClassElementConst(context, method);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("public private x: int = 5;") == std::string::npos) {
        std::cout << "Fail to find class element." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test case for ClassElement API.
 */
static bool ClassElementHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindClass);
    if (classDecl == nullptr) {
        return false;
    }
    es2panda_AstNode *classDef = g_impl->ClassDeclarationDefinition(context, classDecl);
    size_t bodySize = 0;
    es2panda_AstNode **body = g_impl->ClassDefinitionBody(context, classDef, &bodySize);
    es2panda_AstNode *methodDef = body[0];
    if (!SetAndGetClassElementValue(context, ast, methodDef)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ClassElementHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
