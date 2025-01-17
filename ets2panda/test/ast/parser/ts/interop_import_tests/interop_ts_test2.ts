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

// The parameter type is primitive
export function foo(a1: string, a2: number) {}

//The parameter type is a reference type
export class MyClass {}
export function bar(a1: MyClass) {}
export function runCallBack(cb: (msg: string | number) => void) {
    cb("123");
    cb(123);
}
export function testMyFunction(x: Function) {}

export interface MyInface {
    data: number;
}
export function testMyInterface(iface: MyInface) {}
export let obj: MyInface = {data: 0};