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
 *   AstNodeIterateConst
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart
 *   CreateIdentifier1
 *   CreateTSArrayType
 *   DestroyConfig
 *   IsSpreadElement
 *   SpreadElementArgument
 *   SpreadElementArgumentConst
 *   SpreadElementDecoratorsConst
 *   SpreadElementIsOptionalConst
 *   SpreadElementSetOptional
 *   SpreadElementSetTsTypeAnnotation
 *   SpreadElementTypeAnnotationConst
 *   SpreadElementValidateExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *spreadElement = nullptr;
static es2panda_Context *g_ctx = nullptr;
static auto source = std::string(R"(
function main() {
    let arr = Array.of(...([1, 2, 3] as Object[]));
}
)");

static void FindSpreadElement(es2panda_AstNode *ast)
{
    if (g_impl->IsSpreadElement(ast)) {
        spreadElement = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindSpreadElement);
}

/*
 *    Test SpreadElement Api
 */
static bool TestSpreadElement(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *Argument = g_impl->SpreadElementArgument(context, ast);
    if (Argument == nullptr) {
        std::cout << "No argument found." << std::endl;
        return false;
    }

    const es2panda_AstNode *ArgumentConst = g_impl->SpreadElementArgumentConst(context, ast);
    if (ArgumentConst == nullptr) {
        std::cout << "No argument found." << std::endl;
        return false;
    }

    if (g_impl->SpreadElementIsOptionalConst(context, ast)) {
        std::cout << "SpreadElement is optional." << std::endl;
        return false;
    }

    g_impl->SpreadElementSetOptional(context, ast, false);

    es2panda_AstNode *typeAnnotation = g_impl->SpreadElementTypeAnnotationConst(context, ast);
    if (typeAnnotation != nullptr) {
        std::cout << "No type annotation found." << std::endl;
        return false;
    }

    return true;
}

static bool SpreadElementHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindSpreadElement);
    if (spreadElement == nullptr) {
        std::cout << "No decorator found." << std::endl;
        return false;
    }

    g_impl->AstNodeIterateConst(context, ast, FindSpreadElement);
    if (!TestSpreadElement(context, spreadElement)) {
        std::cerr << "SpreadElement Api Test Fail." << std::endl;
        return false;
    }
    std::cout << "SpreadElement Api Test Pass." << std::endl;
    size_t elementsCount = 0;
    es2panda_AstNode **decorators = g_impl->SpreadElementDecoratorsConst(g_ctx, spreadElement, &elementsCount);
    if (decorators == nullptr) {
        std::cout << "No decorator found." << std::endl;
        return false;
    }

    es2panda_AstNode *partName = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("Object"));
    es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart(g_ctx, partName, nullptr, nullptr);
    es2panda_AstNode *ference = g_impl->CreateETSTypeReference(g_ctx, part);
    es2panda_AstNode *arrayType = g_impl->CreateTSArrayType(g_ctx, ference);
    g_impl->SpreadElementSetTsTypeAnnotation(g_ctx, spreadElement, arrayType);

    es2panda_ValidationInfo *validationInfo = g_impl->SpreadElementValidateExpression(g_ctx, spreadElement);
    if (validationInfo == nullptr) {
        std::cout << "No validation info found." << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, SpreadElementHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND