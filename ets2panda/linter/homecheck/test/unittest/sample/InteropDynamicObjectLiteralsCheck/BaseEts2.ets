/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

'use static'

import { A } from './ExportTs'
import { B } from './ExportEts1'

function test1() {
  let obj: A = { name: 'xyz'};
  let _ = obj instanceof A;
}

function test2() {
  let obj: B = {v: 2};
  let obj2 = obj;
  let _ = obj2 instanceof B;
}

class ParamCheck {
  test3() {
    let obj: A = { name: 'xyz'};
    this.test4(obj);
  }

  test4(obj: A) {
    let _ = obj instanceof A;
  }
}

class ConditionCheck1 {
  test3() {
    let obj: A = { name: 'xyz'};
    this.test4(obj);
  }

  test4(obj: A) {
    if (obj instanceof A) {

    }
  }
}

class ConditionCheck2 {
  test3() {
    let obj: B = {v: 2};
    this.test4(obj, false);
  }

  test4(obj: B, cond: boolean) {
    if (obj instanceof B && cond) {

    }
  }
}

class ReturnValueCheck {
  test3() {
    let obj: B = {v: 2};
    return obj;
  }

  test4() {
    let obj2 = this.test3();
    let _ = obj2 instanceof B;
  }
}