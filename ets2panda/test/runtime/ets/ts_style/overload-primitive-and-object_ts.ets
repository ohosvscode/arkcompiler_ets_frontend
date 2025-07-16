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

let res: number = 0;
function foo(i: int, j: int): void
function foo(i: number, j: Number): void

function foo(...args: Any[]): Any {
    if (args.length !== 2) {
        throw new Error("foo() requires exactly 2 arguments");
    }
    if (typeof args[0] === 'int' && typeof args[1] === 'int') {
        res = 19;
    } else if (typeof args[0] === 'number' && args[1] instanceof Number) {
        res = 21;
    }

}

function boo(x: Number, y: number)
function boo(x: number, y: Number)

function boo(...args: Any[]): Any {
    if (args.length !== 2) {
        throw new Error("boo() requires exactly 2 arguments");
    }
    if (args[0] instanceof Number && typeof args[1] === 'number') {
        res = 34;
    } else if (typeof args[0] === 'number' && args[1] instanceof Number) {
        res = 47;
    }

}

function main(): void {
    let n: Number = new Number();
    foo(1, n);
    assertEQ(res, 21);
    boo(6 as Number, 8);
    assertEQ(res, 34);
}
