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

let kk: number = Math.pow(6.0, 3.0);
console.log(kk);

let k: number = Math.pow(5.0, 2.0);
console.log(k);

k = Math.pow(k, 2.0);
console.log(k);

k = Math.pow(-1.0, Infinity);
console.log(k);

export function pow2(num: number): number {
  return Math.pow(num, 2.0)
}

const num: number = 1.0;
switch (num) {
    case Math.pow(2.0, 5.0):
        console.log('First match');
    case Math.pow(2.0, 5.0):
        console.log('Second match');
        break;
    default:
        console.log('No match');
}

class A2 {
    readonly a: number;
constructor(a: number = 0.0) {
    this.a = a;
    let b: number = Math.pow(2.0, 5.0);
}
}