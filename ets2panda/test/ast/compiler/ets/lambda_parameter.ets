/*
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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

function identity<A>(a: A): A {
  return a;
}

class MyArray<T> {
  map(callbackfn: (value: T, index: number) => void) { }
}

function main() {
  let x = /* @@ label1 */[1, 2, 3].map(/* @@ label2 */identity)[0];

  let a = new MyArray<int>();
  a.map(/* @@ label3 */<A>(a: A): A => {return a });
  /* @@ label4 */a.map(/* @@ label5 */identity);
}

/* @@@ label1 Error TypeError: No matching call signature for map(<A>(a: A) => A) */
/* @@@ label1 Error TypeError: Indexed access is not supported for such expression type. */
/* @@@ label2 Error TypeError: Type '<A>(a: A) => A' is not compatible with type '(value: Int, index: Double, array: Array<Int>) => A' at index 1 */
/* @@@ label2 Error TypeError: Type '<A>(a: A) => A' is not compatible with type '(value: Int, index: Double, array: ReadonlyArray<Int>) => A' at index 1 */
/* @@@ label3 Error TypeError: Type '<A>(a: A) => A' is not compatible with type '(value: Int, index: Double) => void' at index 1 */
/* @@@ label4 Error TypeError: No matching call signature for map(<A>(a: A) => A) */
/* @@@ label5 Error TypeError: Type '<A>(a: A) => A' is not compatible with type '(value: Int, index: Double) => void' at index 1 */
