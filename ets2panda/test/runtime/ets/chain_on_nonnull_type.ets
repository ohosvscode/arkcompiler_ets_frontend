/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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

// spec 7.13: If an expression is not of a nullish type, then the chaining operator has no effect.

class A {
    x: int = 1
}

function test1(a: A) {
    let i: int = a?.x  // `a` is non-nullish, `i` is int, but not an union
    assertEQ(i, 1)
}

function test2(arr: A[]) {
    let len = arr?.length // `arr` is non-nullish, `len` is int, but not an union
    assertEQ(len, 2)
}

function main() {
    test1(new A())
    test2([new A(), new A()])
}
