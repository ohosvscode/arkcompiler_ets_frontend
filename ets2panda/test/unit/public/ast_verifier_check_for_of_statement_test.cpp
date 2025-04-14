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
#include "ast_verifier_test.h"

using ark::es2panda::compiler::ast_verifier::CheckForOfStatement;

namespace {
TEST_F(ASTVerifierTest, FunctionForOfStatement)
{
    char const *text = R"(
        const fruits = ["apple", "banana", "orange"];
        for (let i = 0; i < fruits.length; i++) {
            console.log(fruits[i]);
        }
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, text)
    {
        EXPECT_TRUE(Verify<CheckForOfStatement>());
    }
}

TEST_F(ASTVerifierTest, FunctionForOfStatement1)
{
    char const *text = R"(
        const fruits = ["apple", "banana", "orange"];
        for (const fruit of fruits) {
            console.log(fruit);
        }
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, text)
    {
        EXPECT_TRUE(Verify<CheckForOfStatement>());
    }
}

TEST_F(ASTVerifierTest, FunctionForOfStatement2)
{
    char const *text = R"(
        const fruits = ["apple", "banana", "orange"];
        for (const fruit of fruits) {
            console.log(fruit);
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckForOfStatement>(ExpectVerifierMessage {"There is no for-of statement after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionForOfStatement3)
{
    char const *text = R"(
        const message = "Hello";
        for (const char of message) {
            console.log(char);
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckForOfStatement>(ExpectVerifierMessage {"There is no for-of statement after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionForOfStatement4)
{
    char const *text = R"(
        const nums = [1, 2, 3];
        for (const num of nums) {
            console.log(num);
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckForOfStatement>(ExpectVerifierMessage {"There is no for-of statement after Lowerings"}));
    }
}

}  // namespace
