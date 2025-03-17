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
 #include "ir/astNode.h"
 #include "checker/ETSchecker.h"
 #include "ir/base/classProperty.h"
 using ark::es2panda::compiler::ast_verifier::CheckForOfStatement;

 namespace {
 TEST_F(ASTVerifierTest, FunctionForOfStatement)
 {
     char const *text = R"(
        class A {
            data: string[] = ['a', 'b', 'c'];
            $_iterator() {
            return new CIterator(this);
            }
        }

        class CIterator implements Iterator<string> {
            index = 0;
            base: A;
            constructor (base: A) {
                this.base = base;
            }
            next(): IteratorResult<string> {
                if (this.index >= this.base.data.length) {
                    return {
                        done: true,
                        value: undefined
                    }
                }
                return {
                done: this.index >= this.base.data.length,
                value: this.base.data[this.index++]
                }
            }
        }

        function main(): void {
            let res = "";
            let a = new A();
            for (let x of a) res += x;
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
        class A {
            data: string[] = ['a', 'b', 'c'];
            
            [Symbol.iterator]() {
                return new CIterator(this);
            }
        }

        class CIterator implements Iterator<string> {
            index = 0;
            base: A;

            constructor(base: A) {
                this.base = base;
            }

            next(): IteratorResult<string> {
                if (this.index >= this.base.data.length) {
                    return {
                        done: true,
                        value: undefined
                    };
                }
                return {
                    done: false,
                    value: this.base.data[this.index++]
                };
            }
        }

        function main(): void {
            let res = "";
            const a = new A();

            for (const x of a) {
                res += x;
            }
            console.log(res);
        }

        main();
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, text)
    {
        EXPECT_TRUE(Verify<CheckForOfStatement>(ExpectVerifierMessage {"Ast_Verifier checks For Of Statement"}));
    }
 }
 
 TEST_F(ASTVerifierTest, FunctionForOfStatement2)
 {
    char const *text = R"(
        let a = [1, 2, 3];
        let b = [-1, -2, 1, 2, 3, -3, -4];
    )";
    CONTEXT(ES2PANDA_STATE_CHECKED, text)
    {
        EXPECT_TRUE(Verify<CheckForOfStatement>());
    }
 }

 }  // namespace
 