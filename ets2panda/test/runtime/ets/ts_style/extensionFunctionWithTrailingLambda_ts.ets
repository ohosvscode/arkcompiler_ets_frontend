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

function foo(this: Fruit, cb: () => void): int

function foo(cb: () => void): int

function foo(...args: Any[]): Any {
    const cb = args[0];

    if (typeof cb !== 'function') {
        throw new Error('Callback must be a function');
    }
    cb();
    if (args.length === 1 && this === undefined) {
        return 1;
    } else {
        return 3;
    }
}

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
