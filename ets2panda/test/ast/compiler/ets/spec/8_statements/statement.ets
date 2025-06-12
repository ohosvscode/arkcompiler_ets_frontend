/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * CHAPTER 8.1
 * statement:
 *     expressionStatement
 *     | block
 *     | localDeclaration
 *     | ifStatement
 *     | loopStatement
 *     | breakStatement
 *     | continueStatement
 *     | returnStatement
 *     | switchStatement
 *     | throw Statement
 *     | tryStatement
 *     ;
 */

let x = 10;

{}

const c = 20;

if (true) console.log("true");

for (let i = 0; i < 1; i++) {}

for (let i = 0; i < 4; i++) {
    if (i == 1) {
        continue; 
    }
    if (i == 3) {
        break; 
    }
}

function add(number1: number, number2: number) {
    return number1 + number2;
}

switch (x) {}

function riskyFunction() {};
try {
    riskyFunction();
} catch (error) {
    throw new Error();
}
finally {}
