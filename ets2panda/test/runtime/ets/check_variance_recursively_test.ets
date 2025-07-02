/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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
 
// object types are identical structurally

class A {
    kind: 'A' = 'A';
    foo: number = 0;
}

class B {
    kind: 'B' = 'B';
    foo: boolean = false;
}

class C<T> {
    kind: 'C' = 'C';
    foo: T = null as T;
}

interface I {
    kind: 'I' = 'I';
    foo: Date;
}

// Define explicit interfaces for inline object types
interface FooRegExp {
    kind: 'FooRegExp' = 'FooRegExp';
    foo: RegExp;
}

interface FooString {
    kind: 'FooString' = 'FooString';
    foo: string;
}

let a: FooRegExp = { kind: 'FooRegExp', foo: new RegExp("test") };
let b: FooString = { kind: 'FooString', foo: "bar" };

// Helper function to create strongly-typed objects
function createA(): A {
    return new A();
}

function createB(): B {
    return new B();
}

function createC<T>(value: T): C<T> {
    const c = new C<T>();
    c.foo = value;
    return c;
}

function createI(date: Date): I {
    return { kind: 'I', foo: date };
}

function createFooRegExp(value: RegExp): FooRegExp {
    return { kind: 'FooRegExp', foo: value };
}

function createFooString(value: string): FooString {
    return { kind: 'FooString', foo: value };
}

// Discriminated union version of foo5
function foo5(x: A | B): void {
    if (x.kind === 'A') {
        // handle A
        console.log("A: foo is number");
    } else {
        // handle B
        console.log("B: foo is boolean");
    }
}

// Discriminated union version of foo5b
function foo5b(x: A | C<string>): void {
    if (x.kind === 'A') {
        // handle A
        console.log("A: foo is number");
    } else {
        // handle C<string>
        console.log("C<string>: foo is string");
    }
}

// Discriminated union version of foo6
function foo6(x: A | I): void {
    if (x.kind === 'I') {
        // handle I
        console.log("I: foo is Date");
    } else {
        // handle A
        console.log("A: foo is number");
    }
}

// Discriminated union version of foo7
function foo7(x: A | FooRegExp): void {
    if (x.kind === 'FooRegExp') {
        // handle FooRegExp
        console.log("x is like 'a': foo is RegExp");
    } else {
        // handle A
        console.log("A: foo is number");
    }
}

// Discriminated union version of foo8
function foo8(x: B | I): void {
    if (x.kind === 'I') {
        // handle I
        console.log("I: foo is Date");
    } else {
        // handle B
        console.log("B: foo is boolean");
    }
}

// Discriminated union version of foo9
function foo9(x: B | C<string>): void {
    if (x.kind === 'C') {
        // handle C<string>
        console.log("C<string>: foo is string");
    } else {
        // handle B
        console.log("B: foo is boolean");
    }
}

// Discriminated union version of foo10
function foo10(x: B | FooRegExp): void {
    if (x.kind === 'FooRegExp') {
        // handle FooRegExp
        console.log("x is like 'a': foo is RegExp");
    } else {
        // handle B
        console.log("B: foo is boolean");
    }
}

// Discriminated union version of foo11
function foo11(x: B | FooString): void {
    if (x.kind === 'FooString') {
        // handle FooString
        console.log("x is like 'b': foo is string");
    } else {
        // handle B
        console.log("B: foo is boolean");
    }
}

// Discriminated union version of foo12
function foo12(x: I | C<string>): void {
    if (x.kind === 'I') {
        // handle I
        console.log("I: foo is Date");
    } else {
        // handle C<string>
        console.log("C<string>: foo is string");
    }
}

// Discriminated union version of foo13
function foo13(x: I | FooRegExp): void {
    if (x.kind === 'FooRegExp') {
        // handle FooRegExp
        console.log("x is like 'a': foo is RegExp");
    } else {
        // handle I
        console.log("I: foo is Date");
    }
}

// Discriminated union version of foo14
function foo14(x: I | FooString): void {
    if (x.kind === 'FooString') {
        // handle FooString
        console.log("x is like 'b': foo is string");
    } else {
        // handle I
        console.log("I: foo is Date");
    }
}