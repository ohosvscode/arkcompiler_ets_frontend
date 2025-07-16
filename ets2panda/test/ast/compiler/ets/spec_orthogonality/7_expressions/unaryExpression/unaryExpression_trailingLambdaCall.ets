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
 * CHAPTER 7.20
 * unaryExpression: 
 *     expression '++'
 *     | expression '--'
 *     | '++' expression
 *     | '--' expression
 *     | '+' expression
 *     | '-' expression
 *     | '~' expression
 *     | '!' expression
 *     ;
 *
 * CHAPTER 17.13
 * trailingLambdaCall:
 *     ( objectReference '.' identifier typeArguments?
 *     | expression ('?.' | typeArguments)?
 *     )
 *     arguments block
 *     ;
 */

class Calculator {
    calculate(a: number, b: number, operation: (x: number, y: number) => number): number {
        return operation(a, b);
    }
}

let a: number = 5;
let b: number = 10;
const calculator = new Calculator();
const result1 = calculator.calculate(++a, --b, (x, y) => x + y);
