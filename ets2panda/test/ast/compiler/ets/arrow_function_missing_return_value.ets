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

const f = /* @@ label1 */():number => {}
let g = /* @@ label2 */():number => {}
function main(): void {
    let h = /* @@ label3 */():number => {}
    const i = /* @@ label4 */():number => {}
}

/* @@@ label1 Error TypeError: Function with a non void return type must return a value. */
/* @@@ label2 Error TypeError: Function with a non void return type must return a value. */
/* @@@ label3 Error TypeError: Function with a non void return type must return a value. */
/* @@@ label4 Error TypeError: Function with a non void return type must return a value. */