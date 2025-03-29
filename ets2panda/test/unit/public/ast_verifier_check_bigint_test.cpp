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

using ark::es2panda::compiler::ast_verifier::CheckBigInt;

namespace {
TEST_F(ASTVerifierTest, FunctionBigInt)
{
    char const *text = R"(
        class C {
            public a: int = 1;
        }
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, text)
    {
        EXPECT_TRUE(Verify<CheckBigInt>());
    }
}

TEST_F(ASTVerifierTest, FunctionBigIn1)
{
    char const *text = R"(
        class C {
            public v = 1234567890n;
        }
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, text)
    {
        EXPECT_TRUE(Verify<CheckBigInt>());
    }
}

TEST_F(ASTVerifierTest, FunctionBigInt2)
{
    char const *text = R"(
        class C {
            public v = 1234567890n;
        }
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, text)
    {
        EXPECT_TRUE(Verify<CheckBigInt>(ExpectVerifierMessage {"Ast_Verifier checks function bigint"}));
    }
}

TEST_F(ASTVerifierTest, FunctionBigInt3)
{
    char const *text = R"(
        class C {
            public v = 1234567890n;
            b = (new C().v === 987654321987654321n);
        }  
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, text)
    {
        EXPECT_TRUE(Verify<CheckBigInt>(ExpectVerifierMessage {"Ast_Verifier checks function bigint"}));
    }
}

TEST_F(ASTVerifierTest, FunctionBigInt4)
{
    char const *text = R"(
        class C {
            v:bigint = 34562n;
        }
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, text)
    {
        EXPECT_TRUE(Verify<CheckBigInt>(ExpectVerifierMessage {"Ast_Verifier checks function bigint"}));
    }
}

}  // namespace
