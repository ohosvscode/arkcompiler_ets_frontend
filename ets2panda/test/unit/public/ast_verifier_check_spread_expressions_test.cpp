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

using ark::es2panda::compiler::ast_verifier::CheckSpreadExpressions;

namespace {
TEST_F(ASTVerifierTest, FunctionSpreadExpressions)
{
    char const *text = R"(
        let a = [1, 2, 3];
        let b = [-1, -2, ...a, -3, -4];
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, text)
    {
        EXPECT_TRUE(Verify<CheckSpreadExpressions>());
    }
}

TEST_F(ASTVerifierTest, FunctionSpreadExpressions1)
{
    char const *text = R"(
        let a = [1, 2, 3];
        let b = [-1, -2, 1, 2, 3, -3, -4];
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckSpreadExpressions>());
    }
}

TEST_F(ASTVerifierTest, FunctionSpreadExpressions2)
{
    char const *text = R"(
        let a = [1, 2, 3];
        let b = [-1, -2, ...a, -3, -4];
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckSpreadExpressions>(ExpectVerifierMessage {"There is no spread expressions after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionSpreadExpressions3)
{
    char const *text = R"(
        let arr = [d, e, f, g];
        let brr = [a, b, c, ...arr, h];
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckSpreadExpressions>(ExpectVerifierMessage {"There is no spread expressions after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionSpreadExpressions4)
{
    char const *text = R"(
        let arr = ["ddd", "eee", "fff", "ggg"];
        let brr = ["aaa", "bbb", "ccc", ...arr, "hhh"];
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckSpreadExpressions>(ExpectVerifierMessage {"There is no spread expressions after Lowerings"}));
    }
}

}  // namespace
