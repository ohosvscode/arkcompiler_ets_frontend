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
/**
 * Covered C API List:
 *   AssertStatementSecondConst
 *   AllocMemory
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   CreateConfig
 *   CreateContextFromString
 *   CreateNumberLiteral1
 *   CreateTemplateElement1
 *   CreateTemplateLiteral
 *   DestroyConfig
 *   IsTemplateLiteral
 *   TemplateLiteralExpressionsConst
 *   TemplateLiteralQuasisConst
 *   UpdateTemplateLiteral
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *templateLiteral = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
function main() {
    let a = `Value is ${5}`;
}
)");

static void FindTemplateLiteralLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsTemplateLiteral(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindTemplateLiteralLet);
        return;
    }
    templateLiteral = ast;
}

/*
 *  Test the CreateTemplateLiteral scene contents
 */
es2panda_AstNode *CreateTemplateLiteralHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsTemplateLiteral(ast)) {
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral1(g_ctx, 1);
        es2panda_AstNode *templateElement1 =
            g_impl->CreateTemplateElement1(g_ctx, const_cast<char *>("Value is: "), const_cast<char *>("Value is: "));
        es2panda_AstNode *templateElement2 = g_impl->CreateTemplateElement1(g_ctx, const_cast<char *>("Value not is: "),
                                                                            const_cast<char *>("Value not is: "));
        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 2, sizeof(es2panda_AstNode *)));
        properties[0] = templateElement1;
        properties[1] = templateElement2;
        es2panda_AstNode *templateLite =
            g_impl->CreateTemplateLiteral(g_ctx, properties, 2, &numberLiteral, 1, const_cast<char *>("false"));
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, templateLite);
        g_impl->AstNodeSetParent(g_ctx, templateElement1, templateLite);
        g_impl->AstNodeSetParent(g_ctx, templateElement2, templateLite);
        return templateLite;
    }
    return ast;
}

/*
 *  Test the UpdateTemplateLiteral scene contents
 */
es2panda_AstNode *UpdateTemplateLiteralHandle(es2panda_AstNode *ast)
{
    if (g_impl->IsTemplateLiteral(ast)) {
        es2panda_AstNode *numberLiteral = g_impl->CreateNumberLiteral1(g_ctx, 2);
        es2panda_AstNode *templateElement1 =
            g_impl->CreateTemplateElement1(g_ctx, const_cast<char *>("Value is: "), const_cast<char *>("Value is: "));
        es2panda_AstNode *templateElement2 = g_impl->CreateTemplateElement1(g_ctx, const_cast<char *>("Value not is: "),
                                                                            const_cast<char *>("Value not is: "));
        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 2, sizeof(es2panda_AstNode *)));
        properties[0] = templateElement1;
        properties[1] = templateElement2;
        es2panda_AstNode *templateLite =
            g_impl->UpdateTemplateLiteral(g_ctx, ast, properties, 2, &numberLiteral, 1, const_cast<char *>("false"));
        g_impl->AstNodeSetParent(g_ctx, numberLiteral, templateLite);
        g_impl->AstNodeSetParent(g_ctx, templateElement1, templateLite);
        g_impl->AstNodeSetParent(g_ctx, templateElement2, templateLite);
        return templateLite;
    }
    return ast;
}

/*
 *  Test the content of the StatsTemplateLiteral scene property
 */
static bool StatsTemplateLiteral(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    size_t type = 2;
    es2panda_AstNode **quasisConst = g_impl->TemplateLiteralQuasisConst(context, templateLiteral, &type);
    if ((strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *quasisConst), "Value is: ") != 0)) {
        return false;
    }
    es2panda_AstNode **expressionsConst = g_impl->TemplateLiteralExpressionsConst(context, templateLiteral, &type);
    if ((strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *expressionsConst), "2") != 0)) {
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateTemplateLiteralHandle,
                                                const_cast<char *>("CreateTemplateLiteralHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTemplateLiteralLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("`Value is: ${1}Value not is: `") == std::string::npos) {
        std::cout << "Fail to find create template literal value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateTemplateLiteralHandle,
                                                const_cast<char *>("UpdateTemplateLiteralHandle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTemplateLiteralLet);

    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("`Value is: ${2}Value not is: `") == std::string::npos) {
        std::cout << "Fail to find update template literal value." << std::endl;
        return false;
    }

    if (!StatsTemplateLiteral(context, ast)) {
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