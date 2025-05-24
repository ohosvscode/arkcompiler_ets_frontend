"use static"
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

function foo(...number: FixedArray<int>,): int {
    return number[0]
}

function foo2(number: int,): int {
    return number
}

function foo3(, number: int): int {
    return number
}

let a = [1,, 2,]
foo(...a,)
foo(a[0],)
foo(a[0], a[1], ...a,)
foo(a[0],,a[0])
foo(a[0],,)
foo(,a[0])
foo(a[0] a[1])
foo(,)

/* @@? 17:40 Error SyntaxError: Rest parameter must be the last formal parameter. */
/* @@? 25:15 Error SyntaxError: Unexpected token, expected an identifier. */
/* @@? 25:15 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 29:12 Error SyntaxError: Unexpected token ','. */
/* @@? 29:14 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 29:14 Error SyntaxError: Unexpected token '2'. */
/* @@? 29:15 Error SyntaxError: Unexpected token ','. */
/* @@? 29:16 Error SyntaxError: Unexpected token ']'. */
/* @@? 31:5 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 32:1 Error TypeError: No matching call signature for foo(a[0], a[1], ...a) */
/* @@? 32:5 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 32:11 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 32:17 Error TypeError: Spread argument for the rest parameter can be only one. */
/* @@? 33:5 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 33:10 Error SyntaxError: Unexpected token ','. */
/* @@? 33:11 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 33:11 Error SyntaxError: Unexpected token 'a'. */
/* @@? 33:11 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 33:15 Error SyntaxError: Unexpected token ')'. */
/* @@? 34:5 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 34:10 Error SyntaxError: Unexpected token ','. */
/* @@? 35:5 Error SyntaxError: Unexpected token ','. */
/* @@? 35:6 Error SyntaxError: Unexpected token 'a'. */
/* @@? 35:6 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 35:6 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 35:10 Error SyntaxError: Unexpected token ')'. */
/* @@? 36:5 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 36:10 Error SyntaxError: Unexpected token 'a'. */
/* @@? 36:10 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 36:10 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 36:14 Error SyntaxError: Unexpected token ')'. */
/* @@? 37:5 Error SyntaxError: Unexpected token ','. */
