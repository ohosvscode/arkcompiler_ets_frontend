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

//1. char
let a : char = 'a'
assertFalse(a === null)
assertTrue(a !== null)

//2. number
let b : number = 0.2
function foo(): number {
    return 0.1
}

assertFalse(b === null)
assertTrue(b !== null)
assertFalse(foo() === null)
assertTrue(foo() !== null)

let c : int = 1
assertFalse(c === null)
assertTrue(c !== null)

//3. boolean
assertFalse(false === null)
assertTrue(false !== null)

