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

function main () {
  let foo1 = <T> (arg: T): T => arg
  let foo1res1 = foo1<string>("hello")
  let foo1res2 = foo1<number>(12.34)
  let foo1res3 = foo1(8)
  assertEQ(foo1res1, "hello")
  assertEQ(foo1res2, 12.34)
  assertEQ(foo1res3, 8)

  let foo2 = <T> (p:T, q:T): T => p ?? q
  let foo2res1 = foo2<string>("aaa", "bbb")
  let foo2res2 = foo2<number>(111, 222)
  let foo2res3 = foo2(333, 444)
  assertEQ(foo2res1, "aaa")
  assertEQ(foo2res2, 111)
  assertEQ(foo2res3, 333)

  let foo3 = <T>(arr: T[]): T[] => arr
  let foo3res1 = foo3<number>([1, 2, 3])
  let foo3res2 = foo3<string>(["aa", "bb", "cc"])
  assertEQ(foo3res1[0], 1)
  assertEQ(foo3res1[1], 2)
  assertEQ(foo3res1[2], 3)
  assertEQ(foo3res2[0], "aa")
  assertEQ(foo3res2[1], "bb")
  assertEQ(foo3res2[2], "cc")

  let foo4 = <T>(a: T, b: T): boolean => a === b
  assertTrue(foo4<number>(10, 10))
  assertTrue(!foo4<number>(10, 10.01))
  assertTrue(foo4(10, 10))
  assertTrue(foo4<string>("a", "a"))
  assertTrue(!foo4<string>("hello", "world"))
}
