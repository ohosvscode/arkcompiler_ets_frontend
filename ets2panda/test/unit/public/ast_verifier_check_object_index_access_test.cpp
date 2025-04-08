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

using ark::es2panda::compiler::ast_verifier::CheckObjectIndexAccess;

namespace {

TEST_F(ASTVerifierTest, HaveIndexAccessToObject)
{
    char const *text = R"(
        class C {
            public x: int[] = [1, 3, 5];
            get(ind: int = 0): int {
              return this.x[ind];
            }
        }
        function main() {
            let c = new C();
            c.x[2] = c[1];
        }
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, ES2PANDA_STATE_ERROR, text)
    {
        EXPECT_TRUE(Verify<CheckObjectIndexAccess>(
            ExpectVerifierMessage {"There is no indexed access to objects after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, HaveIndexAccessToObject2)
{
    char const *text = R"(
        class C {
            public y: string = 'tests';
        }
        function main() {
            let c = new C();
            c.y = c[0] + 'tests';
        }
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, ES2PANDA_STATE_ERROR, text)
    {
        EXPECT_TRUE(Verify<CheckObjectIndexAccess>(
            ExpectVerifierMessage {"There is no indexed access to objects after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, HaveIndexAccessToObject3)
{
    char const *text = R"(
        class C {
            public x: int[] = [1, 3, 5];
            set(ind: int, val: int): void {
              this.x[ind] = val;
            }
        }
        function main() {
            let c = new C();
            c[1](1, 2);
        }
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, ES2PANDA_STATE_ERROR, text)
    {
        EXPECT_TRUE(Verify<CheckObjectIndexAccess>(
            ExpectVerifierMessage {"There is no indexed access to objects after Lowerings"}));
    }
}

TEST_F(ASTVerifierTest, NotIndexAccessToObject)
{
    char const *text = R"(
        class C {
            public x: int[] = [1, 3, 5];
            get(ind: int = 0): int {
                return this.x[ind];
            }
            set(ind: int, val: int): void {
                this.x[ind] = val;
            }
        }
        function main() {
            let c = new C();
            c.set(1, c.get(2));
        }
    )";
    CONTEXT(ES2PANDA_STATE_LOWERED, text)
    {
        EXPECT_TRUE(Verify<CheckObjectIndexAccess>());
    }
}

}  // namespace
