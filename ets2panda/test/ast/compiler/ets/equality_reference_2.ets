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
    x: string = ""
}
class B {
    y: number = 1
}
class C {
    v: string|number = 2
}
class D {
    b = new A
}
class X extends A {
    m: D = new D
}

function f1(x: A|B, y: C|D) {
    return /* @@ label1 */x == y
}

function f2(x: A|B, y: C) {
    return /* @@ label2 */x == y
}

function f3(x: A, y: C) {
    return /* @@ label3 */x == y
}

function f4(x: A|B, y: C|X|D) {
    return x == y
}

function f5<T>(x: A|T, y: C|D) {
    return x == y
}

function f6<T extends A>(x: A|T, y: C|D) {
    return /* @@ label4 */x == y
}

function f7<T extends A>(x: A, y: C|D|T) {
    return x == y
}

function f8<T extends A>(x: A[][], y: C|D|T[][]) {
    return x == y
}

function f9(x: ()=>A|B, y: ()=>C|D) {
    return /* @@ label5 */x == y
}

function f10<T extends A>(x: ()=>A|B, y: ()=>C|T) {
    return x == y
}

function f11<T extends A>(x: (p: string)=>A|B, y: (p: number)=>C|T) {
    return /* @@ label6 */x == y
}

function f12<T extends A>(x: (p: string)=>A|B, y: (p: "aa"|"bb"|number)=>C|T) {
    return x == y
}

function f13<T extends A>(x: (p: string)=>A|B, y: (p: "aa"|"bb"|number, q:A)=>C|T) {
    return x == y
}

function f14<T extends A>(x: (p: string)=>A|B, y: (p: "aa"|"bb"|number, q?:A)=>C|T) {
    return x == y
}

enum E1 {A = 1, B = 4}
enum E2 {A = "aa", B = "bb"}
function f15(x: E1) {
    return x == 2
}

function f16(x: E1) {
    return x == 4
}

function f17(x: E2) {
    return x == "cc"
}

function f18(a: short, b: long) {
    return a == b
}

/* @@@ label1 Error TypeError: Operator '==' cannot be applied to types 'A|B' and 'C|D'. */
/* @@@ label2 Error TypeError: Operator '==' cannot be applied to types 'A|B' and 'C'. */
/* @@@ label3 Error TypeError: Operator '==' cannot be applied to types 'A' and 'C'. */
/* @@@ label4 Error TypeError: Operator '==' cannot be applied to types 'A' and 'C|D'. */
/* @@@ label5 Error TypeError: Operator '==' cannot be applied to types '() => A|B' and '() => C|D'. */
/* @@@ label6 Error TypeError: Operator '==' cannot be applied to types '(p: String) => A|B' and '(p: Double) => C|T'. */
