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

let myAssertEqual = (actualValue: boolean, expectValue: boolean) => {
  enum E {E1}
}

function test() {
  enum E {E1}

  if (true) {
    enum E {E1}
  }
}

class C {
  enum E {E1}

  foo(){
    enum E {E1}
  }
}

interface I{
   enum E {E1}
}

/* @@? 37:9 Error Syntax error ESY0000: Unexpected token in property key */
/* @@? 29:8 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 29:10 Error Syntax error ESY0016: Unexpected token. */
/* @@? 29:11 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 31:8 Error Syntax error ESY0227: Unexpected token '{'. */
/* @@? 34:1 Error Syntax error ESY0227: Unexpected token '}'. */
/* @@? 37:9 Error Syntax error ESY0228: Unexpected token, expected ','. */
