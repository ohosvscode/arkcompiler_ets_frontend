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

export type function f(): void {
}

export type let x: number = 7

label1:
let x = 77

class A {
    let x: number = 5;
}

function f() {
    struct A {
        let x:number;
    }
    function s(): void {}
}

try
    let x: number = 89
} catch(a: Exception) {
}

try x: number;

try
    let x: number;
catch
finally {}

class A {
    let x: number = 5;
}

throw
"abc"
// there were more errors
/* @@? 23:1 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 23:5 Error TypeError: Variable 'x' has already been declared. */
/* @@? 26:5 Error SyntaxError: Unexpected token 'let'. */
/* @@? 29:1 Error TypeError: Function f is already declared. */
/* @@? 30:5 Error SyntaxError: Illegal start of STRUCT expression. */
/* @@? 31:9 Error SyntaxError: Unexpected token 'let'. */
/* @@? 33:5 Error SyntaxError: Nested functions are not allowed. */
/* @@? 37:5 Error SyntaxError: Expected '{', got 'let'. */
/* @@? 41:1 Error SyntaxError: A try statement should contain either finally clause or at least one catch clause. */
/* @@? 41:5 Error SyntaxError: Expected '{', got 'identification literal'. */
/* @@? 41:8 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 43:1 Error SyntaxError: A try statement should contain either finally clause or at least one catch clause. */
/* @@? 44:5 Error SyntaxError: Expected '{', got 'let'. */
/* @@? 46:9 Error SyntaxError: Unexpected token '{'. */
/* @@? 49:5 Error SyntaxError: Unexpected token 'let'. */
/* @@? 53:1 Error SyntaxError: Illegal newline after throw. */
/* @@? 72:1 Error SyntaxError: Expected '}', got 'end of stream'. */
