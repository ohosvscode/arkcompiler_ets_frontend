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

#include "ir/astNode.h"
#include "lsp/include/api.h"
#include "lsp_api_test.h"
#include "public/es2panda_lib.h"
#include "public/public.h"
#include <gtest/gtest.h>

namespace {
using ark::es2panda::lsp::Initializer;

class LspGetNodeMemberExpressionTests : public LSPAPITests {};

TEST_F(LspGetNodeMemberExpressionTests, GetMemberExpression_PROPERTY_ACCESS)
{
    ark::es2panda::lsp::Initializer initializer;
    const std::string sourceCode = R"(
class Foo {
    bar() {}
}
let foo = new Foo();
foo.bar();
)";
    es2panda_Context *contexts = initializer.CreateContext("GetExpression.ets", ES2PANDA_STATE_CHECKED, sourceCode.c_str());
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "bar";
    auto res = lspApi->getMemberExpression(reinterpret_cast<es2panda_AstNode *>(ast), nodeName);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsMemberExpression());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsMemberExpression()->Property()->ToString(),
              nodeName.data());
    initializer.DestroyContext(contexts);
}

TEST_F(LspGetNodeMemberExpressionTests, GetMemberExpression_ELEMENT_ACCESS)
{
    ark::es2panda::lsp::Initializer initializer;
    const std::string sourceCode = R"(
let obj: Record<string, string> = {
    prop: "value"
};
let propName = "prop";
obj[propName];
)";
    es2panda_Context *contexts = initializer.CreateContext("GetExpression.ets", ES2PANDA_STATE_CHECKED, sourceCode.c_str());
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "propName";
    auto res = lspApi->getMemberExpression(reinterpret_cast<es2panda_AstNode *>(ast), nodeName);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsMemberExpression());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsMemberExpression()->Property()->ToString(),
              nodeName.data());
    initializer.DestroyContext(contexts);
}

TEST_F(LspGetNodeMemberExpressionTests, GetMemberExpression_NotFound)
{
    ark::es2panda::lsp::Initializer initializer;
    const std::string sourceCode = R"(
class Foo {
    bar() {}
}
let foo = new Foo();
foo.bar();
)";
    es2panda_Context *contexts = initializer.CreateContext("GetExpression.ets", ES2PANDA_STATE_CHECKED, sourceCode.c_str());
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "nonexistent";
    auto res = lspApi->getMemberExpression(reinterpret_cast<es2panda_AstNode *>(ast), nodeName);
    ASSERT_EQ(res, nullptr);
    initializer.DestroyContext(contexts);
}

} // namespace