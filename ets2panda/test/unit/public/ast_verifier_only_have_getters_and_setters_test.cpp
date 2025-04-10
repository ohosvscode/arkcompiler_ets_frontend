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

using ark::es2panda::compiler::ast_verifier::OnlyHaveGettersAndSetters;

namespace {

TEST_F(ASTVerifierTest, InterfaceHaveGetterAndsetter)
{
    char const *text = R"(
        interface User {
            get getName(): string;
            set setName(name: string);
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<OnlyHaveGettersAndSetters>());
    }
}

TEST_F(ASTVerifierTest, InterfaceHavePropertieAtBoundPhase)
{
    char const *text = R"(
        interface User {
            name: string;
            get getName(): string;
            set setName(name: string);
        }
    )";
    CONTEXT(ES2PANDA_STATE_BOUND, text)
    {
        EXPECT_TRUE(Verify<OnlyHaveGettersAndSetters>());
    }
}

TEST_F(ASTVerifierTest, InterfaceHavePropertieAtParsedPhase)
{
    char const *text = R"(
        interface User {
            name: string;
            get getName(): string;
            set setName(name: string);
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<OnlyHaveGettersAndSetters>(
            ExpectVerifierMessage {"There is no interfaces with properties after Bound."}));
    }
}

TEST_F(ASTVerifierTest, InterfaceHavePropertieAtParsedPhase2)
{
    char const *text = R"(
        interface User {
            name: string;
            get getName(): string;
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<OnlyHaveGettersAndSetters>(
            ExpectVerifierMessage {"There is no interfaces with properties after Bound."}));
    }
}

TEST_F(ASTVerifierTest, InterfaceHavePropertieAtParsedPhase3)
{
    char const *text = R"(
        interface User {
            num: number;
            set setName(name: string);
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<OnlyHaveGettersAndSetters>(
            ExpectVerifierMessage {"There is no interfaces with properties after Bound."}));
    }
}

}  // namespace
