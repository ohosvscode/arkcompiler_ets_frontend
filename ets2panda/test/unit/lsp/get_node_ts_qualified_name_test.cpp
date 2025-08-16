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

#include <gtest/gtest.h>
#include "ir/astNode.h"
#include "lsp/include/api.h"
#include "lsp_api_test.h"
#include "public/es2panda_lib.h"
#include "public/public.h"

namespace {
class LspGetNodeQualifiedNameTests : public LSPAPITests {};

TEST_F(LspGetNodeQualifiedNameTests, GetTsQualifiedNameTest1)
{
    const std::string sourceCode = R"(
        namespace A {
            export class Box<T> {
                value: T;
            }
        }

        let box =  new A.Box<string>();
    )";
    ark::es2panda::lsp::Initializer initializer;
    es2panda_Context *contexts_ =
        initializer.CreateContext("GetNodeQualifiedNameTest.ets", ES2PANDA_STATE_CHECKED, sourceCode.c_str());

    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);

    const std::string qualifiedName = "box";
    auto res = lspApi->getTsQualifiedName(node, qualifiedName);
    ASSERT_TRUE(res == nullptr);
    initializer.DestroyContext(contexts_);
}

TEST_F(LspGetNodeQualifiedNameTests, GetTsQualifiedNameTest2)
{
    const std::string sourceCode = R"(
        namespace A {
            export class Box<T> {
                value: T;
            }
        }

        let box =  new A.Box<string>();
    )";
    ark::es2panda::lsp::Initializer initializer;
    es2panda_Context *contexts_ =
        initializer.CreateContext("GetNodeQualifiedNameTest.ets", ES2PANDA_STATE_CHECKED, sourceCode.c_str());

    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);

    const std::string qualifiedName = "A.Box";
    auto res = lspApi->getTsQualifiedName(node, qualifiedName);
    ASSERT_TRUE(res != nullptr);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSQualifiedName());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSQualifiedName()->Name(), qualifiedName.data());
    initializer.DestroyContext(contexts_);
}

TEST_F(LspGetNodeQualifiedNameTests, GetTsQualifiedNameTest3)
{
    const std::string sourceCode = R"(
        namespace Outer {
            export class Inner {}
        }
        const obj = new Outer.Inner();
    )";
    ark::es2panda::lsp::Initializer initializer;
    es2panda_Context *contexts_ =
        initializer.CreateContext("GetNodeQualifiedNameTest.ets", ES2PANDA_STATE_CHECKED, sourceCode.c_str());

    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);

    const std::string qualifiedName = "Outer.Inner";
    auto res = lspApi->getTsQualifiedName(node, qualifiedName);
    ASSERT_TRUE(res != nullptr);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSQualifiedName());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSQualifiedName()->Name(), qualifiedName.data());
    initializer.DestroyContext(contexts_);
}

TEST_F(LspGetNodeQualifiedNameTests, GetTsQualifiedNameTest4)
{
    const std::string sourceCode = R"(
        namespace HTTP {
            export namespace Status {
                export type Code = number;
            }
        }
        interface Response {
            status: HTTP.Status.Code;
        }
    )";
    ark::es2panda::lsp::Initializer initializer;
    es2panda_Context *contexts_ =
        initializer.CreateContext("GetNodeQualifiedNameTest.ets", ES2PANDA_STATE_CHECKED, sourceCode.c_str());

    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);

    const std::string qualifiedName = "HTTP.Status.Code";
    auto res = lspApi->getTsQualifiedName(node, qualifiedName);
    ASSERT_TRUE(res != nullptr);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSQualifiedName());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSQualifiedName()->Name(), qualifiedName.data());
    initializer.DestroyContext(contexts_);
}

TEST_F(LspGetNodeQualifiedNameTests, GetTsQualifiedNameTest5)
{
    const std::string sourceCode = R"(
        namespace A {
            export namespace B {
                export class C {}
            }
        }
        const instance = new A.B.C();
    )";
    ark::es2panda::lsp::Initializer initializer;
    es2panda_Context *contexts_ =
        initializer.CreateContext("GetNodeQualifiedNameTest.ets", ES2PANDA_STATE_CHECKED, sourceCode.c_str());

    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);

    const std::string qualifiedName = "A.B.C";
    auto res = lspApi->getTsQualifiedName(node, qualifiedName);
    ASSERT_TRUE(res != nullptr);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSQualifiedName());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSQualifiedName()->Name(), qualifiedName.data());
    initializer.DestroyContext(contexts_);
}
}  // namespace
