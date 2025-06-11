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

let NUMBER: number;
let NUMBER1: number[] = [1, 2];

function foo(): number { return 1; }

class A {
    public a: number;
    static foo() { return 1; }
}

export namespace M {
    export let n: number;
}

let objA = new A();

// number type var
let ResultIsNumber1 = ~NUMBER;
let ResultIsNumber2 = ~NUMBER1[0];

// number type literal
let ResultIsNumber3 = ~1;

// number type expressions
let ResultIsNumber6 = ~objA.a;
let ResultIsNumber7 = ~M.n;
let ResultIsNumber8 = ~NUMBER1[0];
let ResultIsNumber9 = ~foo();
let ResultIsNumber10 = ~A.foo();
let ResultIsNumber11 = ~(NUMBER + NUMBER);

// multiple ~ operators
let ResultIsNumber12 = ~~NUMBER;
let ResultIsNumber13 = ~~~(NUMBER + NUMBER + NUMBER)

// miss assignment operators
~NUMBER;
~foo();
~objA.a;
~M.n;
~objA.a;