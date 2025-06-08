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

using ark::es2panda::compiler::ast_verifier::CheckCompoundAssignment;

namespace {
TEST_F(ASTVerifierTest, FunctionCompoundAssignment)
{
    char const *text = R"(
        function f() {
            return [0, 1, 2];
        }
        function h() {
            return 1;
        }
        f()[h()] += 1;
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, text)
    {
        EXPECT_TRUE(Verify<CheckCompoundAssignment>());
    }
}

TEST_F(ASTVerifierTest, FunctionCompoundAssignment1)
{
    char const *text = R"(
        function f() {
            return [0, 1, 2];
        }
        function h() {
            return 1;
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckCompoundAssignment>());
    }
}

TEST_F(ASTVerifierTest, FunctionCompoundAssignment2)
{
    char const *text = R"(
        function f() {
            return [0, 1, 2];
        }
        f()[1] += 1;
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckCompoundAssignment>(ExpectVerifierMessage {"There is no op= operators after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionCompoundAssignment3)
{
    char const *text = R"(
        function f() {
            return [0, 1, 2];
        }
        f()[1] *= 2;
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckCompoundAssignment>(ExpectVerifierMessage {"There is no op= operators after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionCompoundAssignment4)
{
    char const *text = R"(
        class MyClass {
            num: number = 1;
            constructor() {
                this.num -= 1;
            }
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckCompoundAssignment>(ExpectVerifierMessage {"There is no op= operators after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionCompoundAssignment5)
{
    char const *text = R"(
        class MyClass {
            num: number = 1;
            constructor() {
                this.num++;
            }
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckCompoundAssignment>(ExpectVerifierMessage {"There is no op= operators after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionCompoundAssignment6)
{
    char const *text = R"(
        class MyClass {
            num: number = 1;
            constructor() {
                this.num--;
            }
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(
            Verify<CheckCompoundAssignment>(ExpectVerifierMessage {"There is no op= operators after Lowerings"}));
    }
}

}  // namespace
