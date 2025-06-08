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

using ark::es2panda::compiler::ast_verifier::CheckInterfaceObjectType;

namespace {

TEST_F(ASTVerifierTest, ObjectHaveLiteralsOfInterfaceAtLoweredPhase)
{
    char const *text = R"(
        interface C {
            n:int
            s:string
        }
        let o: C = {n: 33, s: "ouch"};
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, text)
    {
        EXPECT_TRUE(Verify<CheckInterfaceObjectType>());
    }
}

TEST_F(ASTVerifierTest, ObjectLiteralsOfInterface)
{
    char const *text = R"(
        interface C {
            n:int
            s:string
        }
        let o: C;
        o.n = 33;
        o.s = "ouch";
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, text)
    {
        EXPECT_TRUE(Verify<CheckInterfaceObjectType>());
    }
}

TEST_F(ASTVerifierTest, ObjectHaveLiteralsOfInterfaceAtCheckedPhase)
{
    char const *text = R"(
        interface C {
            n:int
            s:string
        }
        let o: C = {n: 33, s: "ouch"};
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, text)
    {
        EXPECT_TRUE(Verify<CheckInterfaceObjectType>(
            ExpectVerifierMessage {"There is no object literal of interface type after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, ObjectHaveLiteralsOfInterfaceAtCheckedPhase1)
{
    char const *text = R"(
        interface Animal {
            name: string;
        }
        interface Dog extends Animal {
            age: number;
        }
        let myDog: Dog = {name: "Buddy", age: 2};
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, text)
    {
        EXPECT_TRUE(Verify<CheckInterfaceObjectType>(
            ExpectVerifierMessage {"There is no object literal of interface type after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, ObjectHaveLiteralsOfInterfaceAtCheckedPhase2)
{
    char const *text = R"(
        interface Config {
            apiUrl: string;
        }
        interface Config {
            timeout: number;
        }
        let config: Config = {apiUrl: "tests", timeout: 5000};
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, ES2PANDA_STATE_ERROR, text)
    {
        EXPECT_TRUE(Verify<CheckInterfaceObjectType>(
            ExpectVerifierMessage {"There is no object literal of interface type after Lowerings"}));
    }
}

}  // namespace
