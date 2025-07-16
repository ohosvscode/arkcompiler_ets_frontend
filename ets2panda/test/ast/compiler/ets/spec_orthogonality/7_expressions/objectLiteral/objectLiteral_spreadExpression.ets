/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 *
 *Licensed under the Apache License, Version 2.0 (the "License");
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
 * CHAPTER 7.5
 * objectLiteral:
 *     '{' valueSequence? '}'
 *     ;
 *
 * CHAPTER 7.6
 * spreadExpression:
 *     '...' expression
 *     ;
 */

class Person {
    name: number[] = [];
    age: number = 0;
}
let array1: number[] = [1, 2, 3];
let array2: number[] = [4, 5];
let b : Person = {name: [...array1, ...array2], age: 25}
