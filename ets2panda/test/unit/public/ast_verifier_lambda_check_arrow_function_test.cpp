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

using ark::es2panda::compiler::ast_verifier::LambdaCheckArrowFunction;

namespace {

TEST_F(ASTVerifierTest, LambdaHaveArrowFunctionAtParsedPhase)
{
    char const *text = R"(
        const add = (a: number, b: number): number => a + b;
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<LambdaCheckArrowFunction>(
            ExpectVerifierMessage {"There is no lambdas with expressions instead of lambda body after Bound"}));
    }
}

TEST_F(ASTVerifierTest, LambdaHaveArrowFunctionAtParsedPhase2)
{
    char const *text = R"(
        const add = (a: string, b: string): string => a + b;
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<LambdaCheckArrowFunction>(
            ExpectVerifierMessage {"There is no lambdas with expressions instead of lambda body after Bound"}));
    }
}

TEST_F(ASTVerifierTest, LambdaHaveArrowFunctionAtParsedPhase3)
{
    char const *text = R"(
        const add = (a: string, b: number): string => a + b;
        const add2 = (a: number, b: number): number => {
            return a + b;
        };
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<LambdaCheckArrowFunction>(
            ExpectVerifierMessage {"There is no lambdas with expressions instead of lambda body after Bound"}));
    }
}

TEST_F(ASTVerifierTest, LambdaHaveArrowFunctionAtBounPhase)
{
    char const *text = R"(
        const add = (a: number, b: number): number => a + b;
    )";
    CONTEXT(ES2PANDA_STATE_BOUND, text)
    {
        EXPECT_TRUE(Verify<LambdaCheckArrowFunction>());
    }
}

TEST_F(ASTVerifierTest, LambdanNoHaveArrowFunction)
{
    char const *text = R"(
        const add = (a: number, b: number): number => {
            return a + b;
        };
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<LambdaCheckArrowFunction>());
    }
}

}  // namespace
