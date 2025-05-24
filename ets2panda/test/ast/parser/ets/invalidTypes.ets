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

class Class1 {
  public x: int;
  public constructor(): int {
    this.x = 15;
    return;
  }
}

let var1: [...number[], ...string[]];

let var2: [...number[], string];

let var3: [number?];

let var4: [number: ...int];

let var5: [number number];

class Class2 {
  static method1(): this {}
}

let var6: [a0: , a1: ];

/* @@? 19:23 Error SyntaxError: Type annotation isn't allowed for constructor. */
/* @@? 25:12 Error SyntaxError: Invalid Type. */
/* @@? 25:12 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 25:12 Error SyntaxError: Unexpected token '...'. */
/* @@? 25:15 Error SyntaxError: Unexpected token 'number'. */
/* @@? 25:23 Error SyntaxError: Unexpected token ','. */
/* @@? 25:25 Error SyntaxError: Unexpected token '...'. */
/* @@? 25:28 Error SyntaxError: Unexpected token 'string'. */
/* @@? 25:36 Error SyntaxError: Unexpected token ']'. */
/* @@? 27:12 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 27:12 Error SyntaxError: Unexpected token '...'. */
/* @@? 27:12 Error SyntaxError: Invalid Type. */
/* @@? 27:15 Error SyntaxError: Unexpected token 'number'. */
/* @@? 27:23 Error SyntaxError: Unexpected token ','. */
/* @@? 27:25 Error SyntaxError: Unexpected token 'string'. */
/* @@? 27:25 Error TypeError: Type name 'string' used in the wrong context */
/* @@? 27:31 Error SyntaxError: Unexpected token ']'. */
/* @@? 29:18 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 29:18 Error SyntaxError: Unexpected token '?'. */
/* @@? 29:19 Error SyntaxError: Unexpected token ']'. */
/* @@? 31:18 Error SyntaxError: Unexpected token ':'. */
/* @@? 31:18 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 31:20 Error SyntaxError: Unexpected token '...'. */
/* @@? 31:23 Error SyntaxError: Unexpected token 'int'. */
/* @@? 31:26 Error SyntaxError: Unexpected token ']'. */
/* @@? 33:19 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 33:19 Error SyntaxError: Unexpected token 'number'. */
/* @@? 33:19 Error TypeError: Type name 'number' used in the wrong context */
/* @@? 33:25 Error SyntaxError: Unexpected token ']'. */
/* @@? 36:21 Error SyntaxError: A 'this' type is available only as return type in a non-static method of a class or struct and extension functions. */
/* @@? 39:12 Error TypeError: Cannot find type 'a0'. */
/* @@? 39:14 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 39:14 Error SyntaxError: Unexpected token ':'. */
/* @@? 39:16 Error SyntaxError: Unexpected token ','. */
/* @@? 39:18 Error SyntaxError: Unexpected token 'a1'. */
/* @@? 39:22 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 39:22 Error SyntaxError: Unexpected token ']'. */
