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

class LspGetNodeTypNamespaceTests : public LSPAPITests {
protected:
    static void SetUpTestSuite()
    {
        initializer_ = new Initializer();
        GenerateContexts(*initializer_);
    }

    static void TearDownTestSuite()
    {
        initializer_->DestroyContext(contexts_);
        delete initializer_;
        initializer_ = nullptr;
    }
    static void GenerateContexts(Initializer &initializer)
    {
        contexts_ = initializer.CreateContext("GetNodeInterfaceTest.ets", ES2PANDA_STATE_CHECKED, R"(type ID = string | number;
type Status = "active" | "inactive" | "pending";
type List<T> = T[];
namespace Models {
    namespace Utils {
        type Formatter<T> = (input: T) => string;
    }
})");
    }
    // NOLINTBEGIN(fuchsia-statically-constructed-objects, cert-err58-cpp)
    static inline es2panda_Context *contexts_ = nullptr;
    static inline Initializer *initializer_ = nullptr;
    // NOLINTEND(fuchsia-statically-constructed-objects, cert-err58-cpp)
};

TEST_F(LspGetNodeTypNamespaceTests, GetTsTypeDeclarationNonExistentTest)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "NonExistentTypeDeclaration";
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);
    auto res = lspApi->getTsTypeAliasDeclaration(node, nodeName);
    ASSERT_TRUE(res == nullptr);
}

TEST_F(LspGetNodeTypNamespaceTests, GetTsTypeDeclarationIDTest)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "ID";
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);
    auto res = lspApi->getTsTypeAliasDeclaration(node, nodeName);
    ASSERT_TRUE(res != nullptr);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSTypeAliasDeclaration());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSTypeAliasDeclaration()->Id()->Name(),
              nodeName.data());
}

TEST_F(LspGetNodeTypNamespaceTests, GetTsTypeDeclarationStatusTest)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "Status";
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);
    auto res = lspApi->getTsTypeAliasDeclaration(node, nodeName);
    ASSERT_TRUE(res != nullptr);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSTypeAliasDeclaration());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSTypeAliasDeclaration()->Id()->Name(),
              nodeName.data());
}

TEST_F(LspGetNodeTypNamespaceTests, GetTsTypeDeclarationGenericTest)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "List";
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);
    auto res = lspApi->getTsTypeAliasDeclaration(node, nodeName);
    ASSERT_TRUE(res != nullptr);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSTypeAliasDeclaration());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSTypeAliasDeclaration()->Id()->Name(),
              nodeName.data());
}

TEST_F(LspGetNodeTypNamespaceTests, GetTsTypeDeclarationChildTest)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "Formatter";
    auto node = reinterpret_cast<es2panda_AstNode *>(ast);
    ASSERT_TRUE(node != nullptr);
    auto res = lspApi->getTsTypeAliasDeclaration(node, nodeName);
    ASSERT_TRUE(res != nullptr);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSTypeAliasDeclaration());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSTypeAliasDeclaration()->Id()->Name(),
              nodeName.data());
}

}  // namespace