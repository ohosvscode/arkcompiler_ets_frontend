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

class A{}

let myAssertEqual = (actualValue: boolean, expectValue: boolean) => {
  type a = A;
}

function test() {
  type a = A;

  if (true) {
    type a = A;
  }
}

class C {
  type a = A;

  foo(){
    type a = A;
  }
}

interface I{
   type a = A;
}

/* @@? 39:9 Error Syntax error ESY0000: Unexpected token in property key */
/* @@? 31:8 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 31:10 Error Syntax error ESY0016: Unexpected token. */
/* @@? 31:12 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 39:9 Error Syntax error ESY0228: Unexpected token, expected ','. */
