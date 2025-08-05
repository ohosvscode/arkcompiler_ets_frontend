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

class LspGetNodeTests : public LSPAPITests {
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
        contexts_ = initializer.CreateContext("GetNodeTest.ets", ES2PANDA_STATE_CHECKED, R"(class Foo {
    Foo = 1;
    bar() {}
    enum Color {
        Red,
        Green,
        Blue
    };
}

const obj = {
    prop: "value"
};)");
    }
    // NOLINTBEGIN(fuchsia-statically-constructed-objects, cert-err58-cpp)
    static inline es2panda_Context *contexts_ = nullptr;
    static inline Initializer *initializer_ = nullptr;
    // NOLINTEND(fuchsia-statically-constructed-objects, cert-err58-cpp)
};

TEST_F(LspGetNodeTests, GetProgramAst1)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto expectedAst = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    auto ast = lspApi->getProgramAst(contexts_);
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(ast), expectedAst);
}

TEST_F(LspGetNodeTests, GetClassDefinition1)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "Foo";
    auto res = lspApi->getClassDefinition(reinterpret_cast<es2panda_AstNode *>(ast), nodeName);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsClassDefinition());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsClassDefinition()->Ident()->Name(),
              nodeName.data());
}

TEST_F(LspGetNodeTests, GetClassProperty1)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "Foo";
    auto res = lspApi->getClassProperty(reinterpret_cast<es2panda_AstNode *>(ast), nodeName);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsClassProperty());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsClassProperty()->Id()->Name(), nodeName.data());
}

TEST_F(LspGetNodeTests, GetProperty)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "prop";
    auto res = lspApi->getProperty(reinterpret_cast<es2panda_AstNode *>(ast), nodeName);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsProperty());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsProperty()->Key()->AsIdentifier()->Name(),
              nodeName.data());
}

TEST_F(LspGetNodeTests, GetIdentifier1)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "Foo";
    auto res = lspApi->getIdentifier(reinterpret_cast<es2panda_AstNode *>(ast), nodeName);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsIdentifier());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsIdentifier()->Name(), nodeName.data());
}

TEST_F(LspGetNodeTests, GetMethodDefinition1)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string nodeName = "bar";
    auto res = lspApi->getMethodDefinition(reinterpret_cast<es2panda_AstNode *>(ast), nodeName);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsMethodDefinition());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsMethodDefinition()->Function()->Id()->Name(),
              nodeName.data());
}

TEST_F(LspGetNodeTests, GetTsEnumDeclaration)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string enumName = "Color";
    auto res = lspApi->getTsEnumDeclaration(reinterpret_cast<es2panda_AstNode *>(ast), enumName);
    ASSERT_TRUE(res != nullptr);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSEnumDeclaration());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSEnumDeclaration()->Key()->Name(),
              enumName.data());
}

TEST_F(LspGetNodeTests, GetTsEnumMember)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(contexts_);
    auto ast = ctx->parserProgram->Ast();
    LSPAPI const *lspApi = GetImpl();
    const std::string memberName = "Red";
    auto res = lspApi->getTsEnumMember(reinterpret_cast<es2panda_AstNode *>(ast), memberName);
    ASSERT_TRUE(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->IsTSEnumMember());
    ASSERT_EQ(reinterpret_cast<ark::es2panda::ir::AstNode *>(res)->AsTSEnumMember()->Name(), memberName.data());
}
}  // namespace