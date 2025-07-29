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

class A {}

function foo(a: Object, x: int): void {
    let b = a as A;
    let c = a as 1;
    let d = a as (x + 1);
    let e = a as (long + 1);
    let f = a as long + 1;
    let g = a as b;
}

/* @@? 20:18 Error SyntaxError: Invalid Type. */
/* @@? 20:18 Error SyntaxError: Unexpected token '1'. */
/* @@? 21:19 Error TypeError: Cannot find type 'x'. */
/* @@? 21:21 Error SyntaxError: Unexpected token, expected ')'. */
/* @@? 21:23 Error SyntaxError: Unexpected token '1'. */
/* @@? 21:24 Error SyntaxError: Unexpected token ')'. */
/* @@? 22:18 Error TypeError: Cannot find type 'b'. */
