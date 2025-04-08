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

using ark::es2panda::compiler::ast_verifier::CheckLambdas;

namespace {
TEST_F(ASTVerifierTest, FunctionLambdas)
{
    char const *text = R"(
        class C {
            private p = 1;
            
            public f(): int {
                let ll = 2;
                let lam = () => {
                    return (this.p + ll);
                };
                return lam();
            }
        }
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, text)
    {
        EXPECT_TRUE(Verify<CheckLambdas>());
    }
}

TEST_F(ASTVerifierTest, FunctionLambdas1)
{
    char const *text = R"(
        class C {
            private p = 1;
            
            public f(): int {
                let ll = 2;
                let lam = () => {
                    return (this.p + ll);
                };
                return lam();
            }
        }
     )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckLambdas>(ExpectVerifierMessage {"There is no lambdas after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionLambdas2)
{
    char const *text = R"(
        class C {
            public async f() {
                return;
            }
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckLambdas>());
    }
}

TEST_F(ASTVerifierTest, FunctionLambdas3)
{
    char const *text = R"(
        const numbers = [1, 2, 3];
        const squares = numbers.map(n => n * n);
     )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckLambdas>(ExpectVerifierMessage {"There is no lambdas after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionLambdas4)
{
    char const *text = R"(
        class Counter {
          count = 0;
          incrementGood() {
            setInterval(() => {
              this.count++;
            }, 1000);
          }
        }
     )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckLambdas>(ExpectVerifierMessage {"There is no lambdas after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, FunctionLambdas5)
{
    char const *text = R"(
        const add = (a: number, b: number): number => a + b;
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckLambdas>(ExpectVerifierMessage {"There is no lambdas after Lowerings"}));
    }
}

}  // namespace
