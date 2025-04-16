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

function foo(f1: (f2: (p?: number) => void) => void) {
    let fn = (p?: number) => {
        console.log((p ?? 0) + 123)
    }
    f1(fn)
}

function test() {
    foo(/* @@ label1 */(f2: (p: string) => void) => {
       f2("a")
    })
}

/* @@@ label1 Error TypeError: Type '(f2: (p: String) => void) => void' is not compatible with type '(f2: (p: Double|undefined) => void) => void' at index 1 */
