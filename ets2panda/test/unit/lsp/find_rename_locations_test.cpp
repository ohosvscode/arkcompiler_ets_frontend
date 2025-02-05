/**
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "lsp/include/find_rename_locations.h"
#include "gtest/gtest.h"
#include "test/utils/ast_verifier_test.h"
#include "public/es2panda_lib.h"
#include "mem/mem_config.h"

using namespace testing;
using namespace ark::es2panda;
using namespace ark::es2panda::ir;

class FindRenameLocationsTest : public test::utils::AstVerifierTest {
protected:
    void SetUp() override {
        AstVerifierTest::SetUp();
        ark::mem::MemConfig::Initialize(1024 * 1024,  // pool_capacity
                                      4 * 1024,       // code_cache_capacity 
                                      4 * 1024,       // compiler_capacity
                                      4 * 1024,       // internal_capacity
                                      4 * 1024,       // runtime_capacity
                                      4 * 1024,       // shared_capacity
                                      4 * 1024);      // metadata_capacity
    }

    void TearDown() override {
        ark::mem::MemConfig::Finalize();
        AstVerifierTest::TearDown();
    }
};

TEST_F(FindRenameLocationsTest, BasicRenameTest) 
{
    const std::string sourceCode = R"(
        let testVar = 42;
        console.log(testVar);
        function useVar() {
            return testVar;
        }
    )";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, sourceCode.c_str(), "test.ets", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto result = lsp::findRenameLocations("test.ets", "1:12", false, false, false, false);
    
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->size(), 3); 
    impl_->DestroyContext(ctx);
}

TEST_F(FindRenameLocationsTest, NonExistentFileTest) 
{
    auto result = lsp::findRenameLocations("nonexistent.ets", "1:1", false, false, false, false);
    EXPECT_FALSE(result.has_value());
}

TEST_F(FindRenameLocationsTest, InvalidPositionTest)
{
    const std::string sourceCode = "let x = 42;";
    
    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, sourceCode.c_str(), "test.ets", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);
    
    auto result = lsp::findRenameLocations("test.ets", "999:999", false, false, impl_, ctx);
    EXPECT_FALSE(result.has_value());
    
    impl_->DestroyContext(ctx);
}

TEST_F(FindRenameLocationsTest, GetSourceFileTest) 
{
    const std::string sourceCode = R"(
        let x = 42;
    )";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, sourceCode.c_str(), "test.ets", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto sourceFile = lsp::getSourceFile("test.ets");
    ASSERT_NE(sourceFile, nullptr);
    
    impl_->DestroyContext(ctx);
}

TEST_F(FindRenameLocationsTest, GetSourceFileNonExistentTest) 
{
    auto sourceFile = lsp::getSourceFile("nonexistent.ets");
    ASSERT_EQ(sourceFile, nullptr);
}

TEST_F(FindRenameLocationsTest, GetValidSourceFileTest) 
{
    const std::string sourceCode = R"(
        let x = 42;
    )";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, sourceCode.c_str(), "test.ets", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    testing::internal::CaptureStderr();
    auto sourceFile = lsp::getValidSourceFile("test.ets");
    std::string stderr_output = testing::internal::GetCapturedStderr();
    
    ASSERT_NE(sourceFile, nullptr);
    ASSERT_TRUE(stderr_output.empty());  
    
    impl_->DestroyContext(ctx);
}

TEST_F(FindRenameLocationsTest, GetValidSourceFileAssertTest) 
{
    testing::internal::CaptureStderr();
    EXPECT_DEATH({
        lsp::getValidSourceFile("nonexistent.ets");
    }, "Could not find source file");
    
    std::string stderr_output = testing::internal::GetCapturedStderr();
    ASSERT_NE(stderr_output.find("Program Files:"), std::string::npos);
}

TEST_F(FindRenameLocationsTest, FindHelperFunctionsTest) 
{
    const std::string sourceCode = R"(
        class TestClass {
            constructor(private name: string) {}
            method() {
                return this.name;
            }
        }
    )";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, sourceCode.c_str(), "test.ets", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto* root = GetAstFromContext<ir::AstNode>(impl_, ctx);
    ASSERT_NE(root, nullptr);

    auto* ctx_impl = reinterpret_cast<public_lib::Context*>(ctx);
    auto allocator = ctx_impl->allocator;
    auto children = lsp::GetChildren(root, allocator);

    auto* identifier = lsp::findFirstIdentifier(root, false, children);
    ASSERT_NE(identifier, nullptr);
    EXPECT_EQ(identifier->Type(), ir::AstNodeType::IDENTIFIER);
    EXPECT_EQ(identifier->AsIdentifier()->Name(), "TestClass");

    auto* expr = lsp::findFirstExpression(root, children);
    ASSERT_NE(expr, nullptr);
    EXPECT_TRUE(expr->IsExpression());

    impl_->DestroyContext(ctx);
}

TEST_F(FindRenameLocationsTest, TypeCheckFunctionsTest) 
{
    const std::string sourceCode = R"(
        class TestClass {}
        function testFunc() {}
        import { something } from 'module';
        export { something };
        type T = string;
        let x = new TestClass();
    )";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, sourceCode.c_str(), "test.ets", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto* root = GetAstFromContext<ir::AstNode>(impl_, ctx);
    ASSERT_NE(root, nullptr);

    auto* ctx_impl = reinterpret_cast<public_lib::Context*>(ctx);
    auto allocator = ctx_impl->allocator;
    auto children = lsp::GetChildren(root, allocator);

    root->Iterate([&](AstNode* node) {
        if (node->Type() == ir::AstNodeType::CLASS_DECLARATION) {
            EXPECT_TRUE(node->IsClassDeclaration());
        }
        if (node->Type() == ir::AstNodeType::FUNCTION_DECLARATION) {
            EXPECT_TRUE(node->IsFunctionDeclaration());
        }
        if (node->Type() == ir::AstNodeType::IMPORT_DECLARATION) {
            EXPECT_TRUE(node->IsImportDeclaration());
        }
        if (node->Type() == ir::AstNodeType::NEW_EXPRESSION) {
            EXPECT_TRUE(node->IsNewExpression());
        }
        return true;
    });

    impl_->DestroyContext(ctx);
}

TEST_F(FindRenameLocationsTest, AdjustedLocationTest) 
{
    const std::string sourceCode = R"(
        class TestClass {
            private name: string;
            constructor(name: string) {
                this.name = name;
            }
        }
    )";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, sourceCode.c_str(), "test.ets", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto* root = GetAstFromContext<ir::AstNode>(impl_, ctx);
    ASSERT_NE(root, nullptr);

    auto* ctx_impl = reinterpret_cast<public_lib::Context*>(ctx);
    auto allocator = ctx_impl->allocator;
    auto children = lsp::GetChildren(root, allocator);

    root->Iterate([&](AstNode* node) {
        if (node->Type() == ir::AstNodeType::PROPERTY && 
            (node->Modifiers() & ModifierFlags::PRIVATE)) {
            auto adjusted = lsp::getAdjustedLocation(node, true, allocator);
            EXPECT_TRUE(adjusted.has_value());
            EXPECT_TRUE((*adjusted)->IsIdentifier());
        }
        return true;
    });

    impl_->DestroyContext(ctx);
}

TEST_F(FindRenameLocationsTest, ComplexAdjustedLocationTest) 
{
    const std::string sourceCode = R"(
        import { Component } from 'module';
        export class MyComponent extends Component {
            constructor() {
                super();
            }
            @State private count: number = 0;
            onClick() {
                this.count++;
            }
        }
    )";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, sourceCode.c_str(), "test.ets", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto* root = GetAstFromContext<ir::AstNode>(impl_, ctx);
    ASSERT_NE(root, nullptr);

    auto* ctx_impl = reinterpret_cast<public_lib::Context*>(ctx);
    auto allocator = ctx_impl->allocator;
    auto children = lsp::GetChildren(root, allocator);

    root->Iterate([&](AstNode* node) {
        auto adjusted = lsp::getAdjustedLocation(node, false, allocator);
        if (node->IsIdentifier() || node->IsProperty()) {
            EXPECT_TRUE(adjusted.has_value());
        }
        if (node->Type() == ir::AstNodeType::IMPORT_DECLARATION) {
            EXPECT_TRUE(adjusted.has_value());
            EXPECT_TRUE((*adjusted)->IsIdentifier() || 
                       (*adjusted)->Type() == ir::AstNodeType::STRING_LITERAL);
        }
        return true;
    });

    impl_->DestroyContext(ctx);
}

TEST_F(FindRenameLocationsTest, SkipOuterExpressionsTest) 
{
    const std::string sourceCode = R"(
        let x = 42;
        let y = <number>x;
        let z = x as number;
    )";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, sourceCode.c_str(), "test.ets", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto* root = GetAstFromContext<ir::AstNode>(impl_, ctx);
    ASSERT_NE(root, nullptr);

    root->Iterate([](AstNode* node) {
        if (node->Type() == ir::AstNodeType::TS_TYPE_ASSERTION ||
            node->Type() == ir::AstNodeType::TS_AS_EXPRESSION) {
            auto* skipped = lsp::skipOuterExpressions(node);
            EXPECT_NE(skipped, nullptr);
            EXPECT_NE(skipped->Type(), ir::AstNodeType::TS_TYPE_ASSERTION);
            EXPECT_NE(skipped->Type(), ir::AstNodeType::TS_AS_EXPRESSION);
        }
        return true;
    });

    impl_->DestroyContext(ctx);
} 