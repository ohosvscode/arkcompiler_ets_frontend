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
    data: number = 0;
    foo(n: number, f: (this: A) => void)

    foo(n: number, f: () => void)

    foo(...args: Any[]): Any {
        if (args.length === 2 && typeof args[0] === "number" && typeof args[1] === "function") {
            const f = args[1] as Function;
            if (args[1].length === 0) {
                f();
            } else if (args[1].length === 1) {
                f.call(this);
            }
        }
    }
}

function foo(this: A, f: (this: A) => void) 

function foo(this: A, n: number, n2: number, f: () => void)

function foo(this: A, f: (this: A) => void, n: number)

function foo(a: A, n: number, f: (this: A) => void)

function foo(a: A, n: number, f: () => void)

function foo(...args: any[]): any {
    if (args.length >= 1 && args.length <= 4) {
        const firstArg = args[0];
        if (args.length === 2 && typeof args[1] === 'function') {
            const f = args[1] as (this: any) => void;
            f.call(firstArg);
            return;
        }
        if (args.length === 4 && typeof args[3] === 'function') {
            const f = args[3] as () => void;
            f();
            return;
        }
        if (args.length === 3 && typeof args[1] === 'function' && typeof args[2] === 'number') {
            const f = args[1] as (this: any) => void;
            f.call(firstArg);
            return;
        }
        if (args.length === 3 && typeof args[2] === 'function') {
            const a = args[0];
            const f = args[2] as (this: any) => void;
            f.call(a);
            return;
        }
        if (args.length === 3 && typeof args[2] === 'function') {
            const f = args[2] as () => void;
            f();
            return;
        }
    }
}

let a = new A();
// function with receiver append trailing lambda with receiver.
a.foo(){ this.data = 1; }
assertEQ(a.data, 1);
foo(a) { this.data = 2; }
assertEQ(a.data, 2);

// function with receiver append trailing lambda.
a.foo(1, 2){ a.data = -1; }
assertEQ(a.data, -1);
foo(a, 1, 2) { a.data = -2; }
assertEQ(a.data, -2);

// function with receiver contain param as lambda with receiver.
let n: number = 3;
a.foo((this: A): void => { this.data = n }, n);
assertEQ(a.data, 3);
foo(a, (this: A): void => { this.data = n + 1 }, n);
assertEQ(a.data, 4);

// normal function append trailing lambda with receiver.
foo(a, n + 2){ this.data = n + 2 };
assertEQ(a.data, 5);

// method append trailing lambda with receiver.
a.foo(n + 3){ this.data = n + 3 };
assertEQ(a.data, 6);

// method append normal trailing lambda.
a.foo(n + 4){ a.data = n + 4 }
assertEQ(a.data, 7);

// normal function append normal trailing lambda.
foo(a, n + 5){ a.data = n + 5 }
assertEQ(a.data, 8);
