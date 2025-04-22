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
 * CHAPTER 7.11
 * functionCallExpression:
 *     expression('?.'| typeArguments)?argumentsblock?
 *     ;
 *
 * CHAPTER 8.6
 * loopStatement:
 *     (identifier ':')?
 *     whileStatement
 *     | doStatement
 *     | forStatement
 *     | forOfStatement
 *     ;
 */

function sum(x: boolean, y: number = 3 + 2, z?: number, ...numbers: number[]): number {
    return 0;
}

let first = [1, 2];
let second = [3, 4];
let unionArray = [...first, ...second];

while(!unionArray) {
    sum(7 == 5, 2, 3);
    break
}
