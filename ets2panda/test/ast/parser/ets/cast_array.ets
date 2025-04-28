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

class A {
  protected name_: char;

  public constructor() {
    this.name_ = c'A';
  }

  public name(): char {
    return this.name_;
  }

  public a(): char {
    return c'A';
  }
}

final class B extends A {
  public constructor() {
    this.name_ = c'B';
  }

  public b(): char {
    return c'B';
  }
}

function main(): void {
  let Bs: B[] = [new B(), new B(), new B()];
  let B_As: A[] = /* @@ label1 */Bs as A[];

  let Object_1: Object = B_As as Object;
  let Object_Bs: B[] = Object_1 as B[];

  let BArrays: B[][] = [[new B()], [new B()], [new B()]];
  let B_AArrays: A[][] = /* @@ label2 */BArrays as A[][];

  let Object_2: Object = B_AArrays as Object;
  let Object_BArrays: B[][] = Object_2 as B[][];
}

/* @@@ label1 Error TypeError: Cannot cast type 'Array<B>' to 'Array<A>'  */
/* @@@ label2 Error TypeError: Cannot cast type 'Array<Array<B>>' to 'Array<Array<A>>'  */
