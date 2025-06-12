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

/**
 * CHAPTER 7
 * expression: 
 *     primaryExpression
 *     | castExpression 
 *     | instanceOfExpression 
 *     | typeOfExpression 
 *     | nullishCoalescingExpression 
 *     | spreadExpression 
 *     | unaryExpression 
 *     | binaryExpression 
 *     | assignmentExpression 
 *     | conditionalExpression 
 *     | stringInterpolation 
 *     | lambdaExpression 
 *     | lambdaExpressionWithReceiver 
 *     | launchExpression 
 *     | awaitExpression
 *     ;
 */

let a = 5;

class X {}
let x1 : X = new X();
let ob : Object = x1 as Object;
let x2 : X = ob as X;

class Animal {}
class Dog extends Animal {}
let animal = new Animal();
let dog = new Dog();

let s: string = "name";
typeof s;

let expression1 = null;
let expression2 = "Default Value";
let x = expression1 ?? expression2;

let array1 = [1, 2, 3];
let array2 = [4, 5];
let array3 = [...array1, ...array2];

let num = 1;
let inc = ++num;

let z = 10 / 2;

let a1 = 5;
let b1 = 10;
let c1 = 15;
a1 = b1 = c1;

let condition = true;
let result = condition ? "True" : "False";

let name = "str";
let greeting = `Hello, ${name}`;

let add = (x: number, y: number) => x + y;

class B {
    foo() {}
}
class A {
    foo() {}
    bar() {
        let lambda = (this: B): void => { this.foo() }
        new B().lambda();
    }
}

let res = launch cof(10);
function cof(a: int): int {
    let res: int;
    return res;
}

async function complexNumberProcessing(n: number) : Promise<number> {
    return n;
}
async function foo() {
    for (let i = 1; i <= 5; i++) {
        await complexNumberProcessing(i);
    }
}
