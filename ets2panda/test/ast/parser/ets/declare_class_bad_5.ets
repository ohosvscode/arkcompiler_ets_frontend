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

declare class A {
  private constructor()
  private foo1() : int
  private get x1() : int
  private set x1(x : int)
}

declare class CIterator implements Iterator<string> {

  public ind_: int;
  public base_: B;

  constructor (base: B)

  override next(): IteratorResult<string>
}

declare class B {
  private [Symbol.iterator] () : CIterator;
}

declare class C {
  private [index: number]: number
}

/* @@? 17:3 Error SyntaxError: Methods or fields should not be decorated with private in ambient class. */
/* @@? 18:3 Error SyntaxError: Methods or fields should not be decorated with private in ambient class. */
/* @@? 19:3 Error SyntaxError: Methods or fields should not be decorated with private in ambient class. */
/* @@? 20:3 Error SyntaxError: Methods or fields should not be decorated with private in ambient class. */
/* @@? 34:3 Error SyntaxError: Methods or fields should not be decorated with private in ambient class. */
/* @@? 38:3 Error SyntaxError: Methods or fields should not be decorated with private in ambient class. */