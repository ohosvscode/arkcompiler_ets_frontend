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

function main(): void {
    let f: Required/* @@ label1 */<()=>void> = () => {};
    let f1: Required/* @@ label2 */<null>;
    let f2: Required/* @@ label3 */<undefined>;
    f2=undefined;
}

/* @@@ label1 Error TypeError: '() => void' is invalid in Required<T> because it cannot be considered as class or interface.  */
/* @@@ label2 Error TypeError: 'null' is invalid in Required<T> because it cannot be considered as class or interface.  */
/* @@@ label3 Error TypeError: 'undefined' is invalid in Required<T> because it cannot be considered as class or interface.  */
