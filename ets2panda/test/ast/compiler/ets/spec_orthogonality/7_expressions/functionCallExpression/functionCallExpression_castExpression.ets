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
 * CHAPTER 7.15
 * castExpression:
 *     expression 'as' type
 *     ;
 */

function sum(x: number, y: int = 3 + 2, z?: number, ...numbers: number[]): Promise<string> {
    return new Promise<string>((resolve, reject) => {
        resolve("a");
    });
}

let arr: number[] = [1, 2, 3];
let flo = 2.3;
let y: int = flo as int;
await sum(5 & 3, y, 3, ...arr);
