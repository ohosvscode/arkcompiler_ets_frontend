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

#include "lsp/include/rename.h"
#include <gtest/gtest.h>
#include <cstddef>
#include "lsp_api_test.h"

TEST_F(LSPAPITests, RenameInfoCreateTriggerSpanForNodeNumberLiteral)
{
    using ark::es2panda::ir::AstNode;

    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, "let number_literal: number = 1234\n",
                                                           "trigger-span-literal.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode = ast->FindChild(
        [](AstNode *node) { return node->IsNumberLiteral() && node->AsNumberLiteral()->Str() == "1234"; });

    ASSERT_NE(targetNode, nullptr);

    auto result = ark::es2panda::lsp::CreateTriggerSpanForNode(targetNode);

    size_t expectedStart = 29;
    size_t expectedLength = 4;

    ASSERT_EQ(result.start, expectedStart);
    ASSERT_EQ(result.length, expectedLength);

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoCreateTriggerSpanForNodeStringLiteral)
{
    using ark::es2panda::ir::AstNode;

    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, "let string_literal: string = \"hello\";\n",
                                                           "trigger-span-string-literal.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode = ast->FindChild(
        [](AstNode *node) { return node->IsStringLiteral() && node->AsStringLiteral()->Str() == "hello"; });

    ASSERT_NE(targetNode, nullptr);

    auto result = ark::es2panda::lsp::CreateTriggerSpanForNode(targetNode);

    size_t expectedStart = 30;
    size_t expectedLength = 5;

    ASSERT_EQ(result.start, expectedStart);
    ASSERT_EQ(result.length, expectedLength);

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoCreateTriggerSpanForNodeEmptyStringLiteral)
{
    using ark::es2panda::ir::AstNode;
    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, "let emptyStr = \"\";",
                                                           "trigger-span-empty-string.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    auto targetNode =
        ast->FindChild([](AstNode *node) { return node->IsStringLiteral() && node->AsStringLiteral()->Str() == ""; });

    ASSERT_NE(targetNode, nullptr);

    auto result = ark::es2panda::lsp::CreateTriggerSpanForNode(targetNode);

    size_t expectedStart = 16;
    size_t expectedLength = 0;

    ASSERT_EQ(result.start, expectedStart);
    ASSERT_EQ(result.length, expectedLength);
}

TEST_F(LSPAPITests, RenameInfoNodeReturnTrueIfNodeIsNull)
{
    using ark::es2panda::ir::AstNode;

    AstNode *nullNode = nullptr;
    bool result = ark::es2panda::lsp::NodeIsMissing(nullNode);
    EXPECT_TRUE(result);
}

TEST_F(LSPAPITests, RenameInfoNodeReturnTrueIfStartEqualEnd)
{
    using ark::es2panda::ir::AstNode;
    using namespace ark::es2panda::lexer;

    es2panda_Context *ctx =
        CreateContextAndProceedToState(impl_, cfg_, "", "StartEqualEnd.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    auto srcPositionStart = SourcePosition(10, 20);
    auto srcPositionEnd = SourcePosition(10, 20);
    auto srcRange = SourceRange(srcPositionStart, srcPositionEnd);

    ast->SetRange(srcRange);
    bool result = ark::es2panda::lsp::NodeIsMissing(ast);
    EXPECT_TRUE(result);
}

TEST_F(LSPAPITests, RenameInfoNodeReturnFalseIfStartNotEqualEnd)
{
    using ark::es2panda::ir::AstNode;
    using namespace ark::es2panda::lexer;

    es2panda_Context *ctx =
        CreateContextAndProceedToState(impl_, cfg_, "", "StartNotEqualEnd.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    auto srcPositionStart = SourcePosition(10, 20);
    auto srcPositionEnd = SourcePosition(15, 20);
    auto srcRange = SourceRange(srcPositionStart, srcPositionEnd);

    ast->SetRange(srcRange);
    bool result = ark::es2panda::lsp::NodeIsMissing(ast);
    EXPECT_FALSE(result);
}