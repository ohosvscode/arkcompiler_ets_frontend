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

#include "lsp_api_test.h"
#include "lsp/include/internal_api.h"
#include "lsp/include/todo_comments.h"

// NOLINTBEGIN
using ark::es2panda::lsp::Initializer;

class TodoCommentsTest : public LSPAPITests {};

TEST_F(TodoCommentsTest, GetTodoCommentsSimpleTodo)
{
    time_t designatedThrottleTime = 123;

    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(designatedThrottleTime, nullptr);

    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("simple-todo.sts", ES2PANDA_STATE_CHECKED, "// TODO: Fix this");

    std::vector<ark::es2panda::lsp::TodoCommentDescriptor> descriptors = {
        ark::es2panda::lsp::TodoCommentDescriptor("TODO", 1)};

    auto comments = ark::es2panda::lsp::GetTodoCommentsImpl(ctx, descriptors, &cancellationToken);

    int expextedVectorSize = 1;
    ASSERT_EQ(comments.size(), expextedVectorSize);
    EXPECT_EQ(comments[0].GetCommentDescriptor().GetText(), "TODO");
    EXPECT_EQ(comments[0].GetMessage(), "TODO: Fix this");

    initializer.DestroyContext(ctx);
}

TEST_F(TodoCommentsTest, GetTodoCommentsSimpleTodoWithName)
{
    time_t designatedThrottleTime = 123;

    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(designatedThrottleTime, nullptr);

    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("simple-todo-name.sts", ES2PANDA_STATE_CHECKED, "// TODO(name): Fix this");

    std::vector<ark::es2panda::lsp::TodoCommentDescriptor> descriptors = {
        ark::es2panda::lsp::TodoCommentDescriptor("TODO", 1)};

    auto comments = ark::es2panda::lsp::GetTodoCommentsImpl(ctx, descriptors, &cancellationToken);

    int expextedVectorSize = 1;
    ASSERT_EQ(comments.size(), expextedVectorSize);
    EXPECT_EQ(comments[0].GetCommentDescriptor().GetText(), "TODO");
    EXPECT_EQ(comments[0].GetMessage(), "TODO(name): Fix this");

    initializer.DestroyContext(ctx);
}

TEST_F(TodoCommentsTest, GetTodoCommentsSimpleHack)
{
    time_t designatedThrottleTime = 123;

    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(designatedThrottleTime, nullptr);

    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("simple-hack.sts", ES2PANDA_STATE_CHECKED, "// HACK: Needs work");

    std::vector<ark::es2panda::lsp::TodoCommentDescriptor> descriptors = {
        ark::es2panda::lsp::TodoCommentDescriptor("HACK", 1)};

    auto comments = ark::es2panda::lsp::GetTodoCommentsImpl(ctx, descriptors, &cancellationToken);

    int expextedVectorSize = 1;
    ASSERT_EQ(comments.size(), expextedVectorSize);
    EXPECT_EQ(comments[0].GetCommentDescriptor().GetText(), "HACK");
    EXPECT_EQ(comments[0].GetMessage(), "HACK: Needs work");

    initializer.DestroyContext(ctx);
}

TEST_F(TodoCommentsTest, GetTodoCommentsBlockCommentTodo)
{
    time_t designatedThrottleTime = 123;

    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(designatedThrottleTime, nullptr);

    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("block-comment.sts", ES2PANDA_STATE_CHECKED, "/* TODO: Fix this */");

    std::vector<ark::es2panda::lsp::TodoCommentDescriptor> descriptors = {
        ark::es2panda::lsp::TodoCommentDescriptor("TODO", 1)};

    auto comments = ark::es2panda::lsp::GetTodoCommentsImpl(ctx, descriptors, &cancellationToken);

    int expextedVectorSize = 1;
    ASSERT_EQ(comments.size(), expextedVectorSize);
    EXPECT_EQ(comments[0].GetCommentDescriptor().GetText(), "TODO");
    EXPECT_EQ(comments[0].GetMessage(), "TODO: Fix this ");

    initializer.DestroyContext(ctx);
}

TEST_F(TodoCommentsTest, GetTodoCommentsMultiLineBlockComment)
{
    time_t designatedThrottleTime = 123;

    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(designatedThrottleTime, nullptr);

    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("multiline-block-comment.sts", ES2PANDA_STATE_CHECKED,
                                                      "/*\n * TODO: Multi-line fix\n */");

    std::vector<ark::es2panda::lsp::TodoCommentDescriptor> descriptors = {
        ark::es2panda::lsp::TodoCommentDescriptor("TODO", 1)};

    auto comments = ark::es2panda::lsp::GetTodoCommentsImpl(ctx, descriptors, &cancellationToken);

    int expextedVectorSize = 1;
    ASSERT_EQ(comments.size(), expextedVectorSize);
    EXPECT_EQ(comments[0].GetCommentDescriptor().GetText(), "TODO");
    EXPECT_EQ(comments[0].GetMessage(), "TODO: Multi-line fix");

    initializer.DestroyContext(ctx);
}

TEST_F(TodoCommentsTest, GetTodoCommentsIgnoresNonComments)
{
    time_t designatedThrottleTime = 123;

    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;

    auto cancellationToken = ark::es2panda::lsp::CancellationToken(designatedThrottleTime, nullptr);

    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("non-comment.sts", ES2PANDA_STATE_CHECKED, "let s = \"TODO: not a comment\"");

    std::vector<ark::es2panda::lsp::TodoCommentDescriptor> descriptors = {
        ark::es2panda::lsp::TodoCommentDescriptor("TODO", 1)};

    auto comments = ark::es2panda::lsp::GetTodoCommentsImpl(ctx, descriptors, &cancellationToken);

    ASSERT_TRUE(comments.empty());

    initializer.DestroyContext(ctx);
}

TEST_F(TodoCommentsTest, GetTodoCommentsMultiLineCodeMultiComments)
{
    time_t designatedThrottleTime = 123;

    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;

    auto cancellationToken = ark::es2panda::lsp::CancellationToken(designatedThrottleTime, nullptr);

    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("multiline-multicomment.sts", ES2PANDA_STATE_CHECKED,
                                                      R"(export function A(a:number): number {return a;}
// TODO: this is a todo comment

// HACK: fix me
export function B(a:number, b:number): number {return a + b;})");

    std::vector<ark::es2panda::lsp::TodoCommentDescriptor> descriptors = {
        ark::es2panda::lsp::TodoCommentDescriptor("TODO", 1), ark::es2panda::lsp::TodoCommentDescriptor("HACK", 1)};

    auto comments = ark::es2panda::lsp::GetTodoCommentsImpl(ctx, descriptors, &cancellationToken);

    int expextedVectorSize = 2;
    int expextedPosOfTodo = 48;
    int expextedPosOfHack = 81;
    ASSERT_EQ(comments.size(), expextedVectorSize);
    EXPECT_EQ(comments[0].GetCommentDescriptor().GetText(), "TODO");
    EXPECT_EQ(comments[0].GetMessage(), "TODO: this is a todo comment");
    EXPECT_EQ(comments[0].GetPosition(), expextedPosOfTodo);
    EXPECT_EQ(comments[1].GetCommentDescriptor().GetText(), "HACK");
    EXPECT_EQ(comments[1].GetMessage(), "HACK: fix me");
    EXPECT_EQ(comments[1].GetPosition(), expextedPosOfHack);

    initializer.DestroyContext(ctx);
}

TEST_F(TodoCommentsTest, GetTodoCommentsMultiLineCodeSameComments)
{
    time_t designatedThrottleTime = 123;

    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;

    auto cancellationToken = ark::es2panda::lsp::CancellationToken(designatedThrottleTime, nullptr);

    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("multiline-duplicate.sts", ES2PANDA_STATE_CHECKED,
                                                      R"(export function A(a:number): number {return a;}
// TODO: this is a duplicate todo comment

// TODO: this is a duplicate todo comment
export function B(a:number, b:number): number {return a + b;})");

    std::vector<ark::es2panda::lsp::TodoCommentDescriptor> descriptors = {
        ark::es2panda::lsp::TodoCommentDescriptor("TODO", 1)};

    auto comments = ark::es2panda::lsp::GetTodoCommentsImpl(ctx, descriptors, &cancellationToken);

    int expextedVectorSize = 2;
    int expextedPosOfTodo = 48;
    int expextedPosOfDuplicateTodo = 91;
    ASSERT_EQ(comments.size(), expextedVectorSize);
    EXPECT_EQ(comments[0].GetCommentDescriptor().GetText(), "TODO");
    EXPECT_EQ(comments[1].GetCommentDescriptor().GetText(), "TODO");
    EXPECT_EQ(comments[0].GetMessage(), "TODO: this is a duplicate todo comment");
    EXPECT_EQ(comments[1].GetMessage(), "TODO: this is a duplicate todo comment");
    EXPECT_EQ(comments[0].GetPosition(), expextedPosOfTodo);
    EXPECT_EQ(comments[1].GetPosition(), expextedPosOfDuplicateTodo);

    initializer.DestroyContext(ctx);
}

TEST_F(TodoCommentsTest, GetTodoCommentsNotTodoComment)
{
    time_t designatedThrottleTime = 123;

    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;

    auto cancellationToken = ark::es2panda::lsp::CancellationToken(designatedThrottleTime, nullptr);

    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("non-comment.sts", ES2PANDA_STATE_CHECKED, "// TODOX not a todo comment");

    std::vector<ark::es2panda::lsp::TodoCommentDescriptor> descriptors = {
        ark::es2panda::lsp::TodoCommentDescriptor("TODO", 1)};

    auto comments = ark::es2panda::lsp::GetTodoCommentsImpl(ctx, descriptors, &cancellationToken);

    ASSERT_TRUE(comments.empty());

    initializer.DestroyContext(ctx);
}

// NOLINTEND
