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

function foo <T> (p: T, q: T): T {
   return p ?? q
}

function main() {
    let a : Object[];
    let b : string[];

    a = [new Object];
    b = ["abc"];

    foo(a, b)
}

/* @@? 27:5 Error TypeError: No matching call signature for foo(Array<Object>, Array<String>) */
/* @@? 27:12 Error TypeError: Type 'Array<String>' is not compatible with type 'Array<Object>' at index 2 */
