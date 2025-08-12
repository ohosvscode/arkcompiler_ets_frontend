/*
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

class A {
    field: string = ""
    testNonNullExpr(): string {
        let test: A | null = null;
        try {
            let field = test!.field;
        } catch (error) {
            return "Error"
        }
        return "Succ"
    }
    testNonNullExpr2(): string {
        let test: A | undefined = undefined;
        try {
            let field = test!.field;
        } catch (error) {
            return "Error"
        }
        return "Succ"
    }
}

function main() {
    let a = new A();
    let result = a.testNonNullExpr();
    arktest.assertEQ(result, "Error");

    let result2 = a.testNonNullExpr2();
    arktest.assertEQ(result2, "Error");
}
