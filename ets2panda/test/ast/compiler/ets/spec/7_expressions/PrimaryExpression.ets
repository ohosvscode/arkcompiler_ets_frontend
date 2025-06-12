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
 * primaryExpression: 
 *     literal 
 *     | namedReference 
 *     | arrayLiteral 
 *     | objectLiteral 
 *     | recordLiteral 
 *     | thisExpression 
 *     | parenthesizedExpression 
 *     | methodCallExpression 
 *     | fieldAccessExpression 
 *     | indexingExpression 
 *     | functionCallExpression 
 *     | newExpression 
 *     | ensureNotNullishExpression
 *     ;
 */

let age = 25;

let PI = 3.14159;

let x5 = [1, 2, 3];

class Person {
    name: string = "";
    age: number = 0;
}

let map: Record<string, number> = {
    "John": 25,
    "Mary": 21,
}

class Person1 {
    name: string;
    constructor(name: string) {
        this.name = name;
    }
    greet(): void {}
}
let person = new Person1('Alice');

let y6 = (5 + 3);

person.greet();

person.name;

let numbers = [1, 2, 3, 4, 5];
numbers[0];

function greet(name: string): void {}
greet('Alice');

class D {
    constructor(p: number) {}
}
new D(5);

let name: string | null = 'Alice';
name!;
