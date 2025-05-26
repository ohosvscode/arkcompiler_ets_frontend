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

class Class1 {
  public x: int;
  public constructor(): int {
    this.x = 15;
    return;
  }
}

let var1: [FixedArray<...number>, FixedArray<...string>];

let var2: [FixedArray<...number>, string];

let var3: [number?];

let var4: [number: ...int];

let var5: [number number];

class Class2 {
  static method1(): this {}
}

let var6: [a0: , a1: ];

/* @@? 19:23 Error SyntaxError: Type annotation isn't allowed for constructor. */
/* @@? 25:12 Error TypeError: FixedArray<T> must have only one type parameter. */
/* @@? 25:23 Error SyntaxError: Invalid Type. */
/* @@? 25:23 Error SyntaxError: Unexpected token, expected '>'. */
/* @@? 25:23 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 25:23 Error SyntaxError: Unexpected token '>'. */
/* @@? 25:26 Error SyntaxError: Unexpected token 'number'. */
/* @@? 25:26 Error TypeError: Type name 'number' used in the wrong context */
/* @@? 25:26 Error TypeError: Bad operand type, the types of the operands must be numeric, same enumeration, or boolean type. */
/* @@? 25:33 Error SyntaxError: Unexpected token ','. */
/* @@? 25:35 Error SyntaxError: Unexpected token 'FixedArray'. */
/* @@? 25:35 Error TypeError: Unresolved reference FixedArray */
/* @@? 25:46 Error SyntaxError: Unexpected token '...'. */
/* @@? 25:49 Error SyntaxError: Unexpected token 'string'. */
/* @@? 25:49 Error TypeError: Type name 'string' used in the wrong context */
/* @@? 25:56 Error SyntaxError: Unexpected token ']'. */
/* @@? 27:12 Error TypeError: FixedArray<T> must have only one type parameter. */
/* @@? 27:23 Error SyntaxError: Invalid Type. */
/* @@? 27:23 Error SyntaxError: Unexpected token, expected '>'. */
/* @@? 27:23 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 27:23 Error SyntaxError: Unexpected token '>'. */
/* @@? 27:26 Error SyntaxError: Unexpected token 'number'. */
/* @@? 27:26 Error TypeError: Bad operand type, the types of the operands must be numeric, same enumeration, or boolean type. */
/* @@? 27:26 Error TypeError: Type name 'number' used in the wrong context */
/* @@? 27:33 Error SyntaxError: Unexpected token ','. */
/* @@? 27:35 Error SyntaxError: Unexpected token 'string'. */
/* @@? 27:35 Error TypeError: Type name 'string' used in the wrong context */
/* @@? 27:41 Error SyntaxError: Unexpected token ']'. */
/* @@? 29:18 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 29:18 Error SyntaxError: Unexpected token '?'. */
/* @@? 29:19 Error SyntaxError: Unexpected token ']'. */
/* @@? 31:18 Error SyntaxError: Unexpected token ':'. */
/* @@? 31:18 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 31:18 Error SyntaxError: Unexpected token ':'. */
/* @@? 31:20 Error SyntaxError: Unexpected token '...'. */
/* @@? 31:23 Error SyntaxError: Unexpected token 'int'. */
/* @@? 31:26 Error SyntaxError: Unexpected token ']'. */
/* @@? 33:19 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 33:19 Error SyntaxError: Unexpected token 'number'. */
/* @@? 33:19 Error TypeError: Type name 'number' used in the wrong context */
/* @@? 33:25 Error SyntaxError: Unexpected token ']'. */
/* @@? 36:21 Error SyntaxError: A 'this' type is available only as return type in a non-static method of a class or struct and extension functions. */
/* @@? 39:12 Error TypeError: Cannot find type 'a0'. */
/* @@? 39:14 Error SyntaxError: Unexpected token ':'. */
/* @@? 39:14 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 39:16 Error SyntaxError: Unexpected token ','. */
/* @@? 39:18 Error SyntaxError: Unexpected token 'a1'. */
/* @@? 39:22 Error SyntaxError: Unexpected token ']'. */
/* @@? 39:22 Error SyntaxError: Label must be followed by a loop statement. */
