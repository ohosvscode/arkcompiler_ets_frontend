"use static"
/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

let a = [1, ..., 2];

[a..., 55] = f();

[...x..., 78]

let f = 8 => 7;

let a = (x: int, y..., ): void => {};

if (x ||= 10) {}

let a = `The ${a+10)}`;

let a = new import(10);

function f(x: int): void {
    super(x);
}

a?.[1+2);

let a = [1, 2, 3);
/* @@? 17:16 Error SyntaxError: Unexpected token ','. */
/* @@? 17:18 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 17:18 Error SyntaxError: Unexpected token '2'. */
/* @@? 17:19 Error SyntaxError: Unexpected token ']'. */
/* @@? 19:3 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 19:3 Error SyntaxError: Unexpected token '...'. */
/* @@? 19:6 Error SyntaxError: Unexpected token ','. */
/* @@? 19:8 Error SyntaxError: Unexpected token '55'. */
/* @@? 19:10 Error SyntaxError: Unexpected token ']'. */
/* @@? 21:5 Error TypeError: Unresolved reference x */
/* @@? 21:6 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 21:6 Error SyntaxError: Unexpected token '...'. */
/* @@? 21:9 Error SyntaxError: Unexpected token ','. */
/* @@? 21:11 Error SyntaxError: Unexpected token '78'. */
/* @@? 21:13 Error SyntaxError: Unexpected token ']'. */
/* @@? 23:11 Error SyntaxError: Unexpected token '=>'. */
/* @@? 23:11 Error SyntaxError: Unexpected token. */
/* @@? 25:5 Error TypeError: Variable 'a' has already been declared. */
/* @@? 25:18 Error TypeError: The type of parameter 'y' cannot be inferred */
/* @@? 25:19 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 25:19 Error SyntaxError: Expected '=>', got '...'. */
/* @@? 25:19 Error SyntaxError: Unexpected token '...'. */
/* @@? 25:24 Error SyntaxError: Identifier expected, got ')'. */
/* @@? 25:32 Error SyntaxError: Unexpected token '=>'. */
/* @@? 25:35 Error SyntaxError: Unexpected token '{'. */
/* @@? 27:7 Error SyntaxError: Unexpected token '||='. */
/* @@? 29:5 Error TypeError: Variable 'a' has already been declared. */
/* @@? 29:20 Error SyntaxError: Expected '}', got ')'. */
/* @@? 31:5 Error TypeError: Variable 'a' has already been declared. */
/* @@? 31:13 Error SyntaxError: Unexpected token 'import'. */
/* @@? 31:13 Error SyntaxError: Import declarations can only be used on the top level and before any other declaration, top level statement or directive. */
/* @@? 31:13 Error SyntaxError: Invalid Type. */
/* @@? 33:10 Error TypeError: Variable 'f' has already been declared. */
/* @@? 34:5 Error TypeError: Call to 'super' must be first statement in constructor */
/* @@? 34:5 Error TypeError: Expected 0 arguments, got 1. */
/* @@? 34:5 Error TypeError: No matching call signature for std.core.Object(int) */
/* @@? 34:10 Error SyntaxError: Unexpected super keyword. */
/* @@? 37:1 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 37:8 Error SyntaxError: Unexpected token, expected ']'. */
/* @@? 39:5 Error TypeError: Variable 'a' has already been declared. */
/* @@? 39:17 Error SyntaxError: Unexpected token ')'. */
/* @@? 39:17 Error SyntaxError: Unexpected token, expected ',' or ']'. */
