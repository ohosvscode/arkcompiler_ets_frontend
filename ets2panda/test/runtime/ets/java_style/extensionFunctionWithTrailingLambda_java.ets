/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

class Fruit {
}

let x: int = 1;

function foo2(this: Fruit, cb: () => void): int {
    cb();
    return 3;
}

function foo1(cb: () => void): int {
    cb();
    return 1;
}

overload foo{ foo1, foo2 }

function asFuncCall() {
    x = 1;
    let fruit = new Fruit();
    let res: int = foo(fruit) { x++ };
    assertEQ(res, 3)
    assertEQ(x, 2)
}

function asMethodCall() {
    x = 1;
    let fruit = new Fruit();
    let res: int = fruit.foo() { x++ };
    assertEQ(res, 3)
    assertEQ(x, 2)
}

function main() {
    asFuncCall();
    asMethodCall();
}
