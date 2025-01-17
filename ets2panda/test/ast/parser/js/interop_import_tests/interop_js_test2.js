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

export let a = null;
export let b = undefined;
export let c = true;
export let d = 1;
export let e = 10n;
export let f = "abc";
export let jsSymbol = Symbol("id");
export let g = new Number(123); // typeof a is "object"
export let h = Number(123); // typeof a is "number"
Number.Prototype.toString = () => {
    return "hello";
}
export let i = Number(123);