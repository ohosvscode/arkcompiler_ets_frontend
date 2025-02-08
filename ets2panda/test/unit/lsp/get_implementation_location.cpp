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
#include <cstddef>

#include "ir/astNode.h"
#include "lsp_api_test.h"
#include "public/es2panda_lib.h"
#include "lsp/include/services/utilities.h"
#include <stdio.h>

TEST_F(LSPAPITests, GILAPIsInitializer_Test)
{
    const char *code = "class C {n: number = 0;constructor() {this.n = 12;};foo():this{return this}}";
    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, code, "dummy-node.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    size_t const offset = 58;
    auto result = ark::es2panda::lsp::GetTouchingToken(ctx, offset, false);
    ASSERT_NE(result, nullptr);
    printf("%s\n", result->DumpJSON().c_str());
    //printf("%s\n", result->Parent()->DumpJSON().c_str());
    EXPECT_TRUE(ark::es2panda::lsp::isInitializer(result));

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GILAPIsInitializer_Test1)
{
    const char *code = "class C {n: number=0;foo():this{return this}};let a: C = new C();";
    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, code, "dummy-node.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    size_t const offset = 10;
    auto result = ark::es2panda::lsp::GetTouchingToken(ctx, offset, false);
    ASSERT_NE(result, nullptr);
    printf("%s\n", result->DumpJSON().c_str());
    
    EXPECT_TRUE(ark::es2panda::lsp::isInitializer(result));

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GILAPIsReturnNode_Test)
{
    const char *code = "function A(a:number, b:number):boolean{ return true;}";
    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, code, "dummy-node.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    size_t const offset = 48;
    auto result = ark::es2panda::lsp::GetTouchingToken(ctx, offset, false);
    ASSERT_NE(result, nullptr);
    printf("%s\n", result->DumpJSON().c_str());
    printf("%s\n", result->Parent()->DumpJSON().c_str());
    EXPECT_TRUE(ark::es2panda::lsp::isReturnNode(result));

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GILAPIsThisNode_Test)
{
    const char *code = "class C {n: number = 0;foo():this{return this}}";
    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, code, "dummy-node.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    size_t const offset = 30;
    auto result = ark::es2panda::lsp::GetTouchingToken(ctx, offset, false);
    ASSERT_NE(result, nullptr);
    printf("%s\n", result->DumpJSON().c_str());
    printf("%s\n", result->Parent()->DumpJSON().c_str());
    EXPECT_TRUE(ark::es2panda::lsp::isThis(result));

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GILAPIsValidImplementation_Test)
{
    const char *code = "function A(){ 1+2; }";
    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, code, "dummy-node.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    size_t const offset = 15;
    auto result = ark::es2panda::lsp::GetTouchingToken(ctx, offset, false);
    ASSERT_NE(result, nullptr);
    printf("%s\n", result->DumpJSON().c_str());
    printf("%s\n", result->Parent()->DumpJSON().c_str());
    EXPECT_TRUE(ark::es2panda::lsp::isValidImplementation(result));

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GILAPIsAsTypeNode_Test)
{
    const char *code = "class Shape {}class Circle extends Shape {x: number = 5}class Square extends Shape {y: string = \"a\"}function createShape(): Shape {return new Circle()}let c2 = createShape() as Circle";
    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, code, "dummy-node.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    size_t const offset = 161;
    auto result = ark::es2panda::lsp::GetTouchingToken(ctx, offset, false);
    ASSERT_NE(result, nullptr);
    printf("%s\n", result->DumpJSON().c_str());
    printf("%s\n", result->Parent()->Parent()->DumpJSON().c_str());
    ASSERT_TRUE(ark::es2panda::lsp::isAsTypeNode(result));

    impl_->DestroyContext(ctx);
}
