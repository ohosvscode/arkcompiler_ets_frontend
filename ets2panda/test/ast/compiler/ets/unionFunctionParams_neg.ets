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
    a: number = 1.0;
    b: number = 2.0;
    c: string = "";
}

class C {
    a: number = 1.0;
    b: number = 2.0;
    c: string = "";
}


function test1(a: Readonly<A>|Readonly<C>): string {
    return a.c + " " + a.a
}

function test2(a: A|C): string {
    return a.c + " " + a.a
}

function test3(a: Required<A>|Required<C>): string {
    return a.c + " " + a.a
}

function main() {
    assertEQ(test1(/* @@ label1 */{a: 1.0}), "1");
    assertEQ(test2(/* @@ label2 */{a: 1.0}), "1");
    assertEQ(test3(/* @@ label3 */{a: 1.0}), "1");
}

/* @@@ label1 Error TypeError: key in class composite should be either identifier or string literal  */
/* @@@ label2 Error TypeError: key in class composite should be either identifier or string literal  */
/* @@@ label3 Error TypeError: key in class composite should be either identifier or string literal  */
