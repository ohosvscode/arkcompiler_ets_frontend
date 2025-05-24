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

try {
    let x = 77
} catch(a: exception)
}

try
    let x = 55
} finally (x)
}


while {}

while x > 0 {}

let a = let x = 77.0;

function f(x: number, ... args: FixedArray<number>) {
    "use strict"
}

function foo() {
    private @annotate
    let a: number = 10;
}

for (let i = 1 in [0, 1, 2]) {}

/* @@? 19:9 Error TypeError: Argument must be an instance of 'Exception' or 'Error' */
/* @@? 19:12 Error TypeError: Cannot find type 'exception'. */
/* @@? 20:1 Error SyntaxError: Expected '{', got '}'. */
/* @@? 23:5 Error SyntaxError: Expected '{', got 'let'. */
/* @@? 24:11 Error SyntaxError: Expected '{', got '('. */
/* @@? 24:11 Error TypeError: Unresolved reference x */
/* @@? 28:7 Error SyntaxError: Expected '(', got '{'. */
/* @@? 28:7 Error TypeError: need to specify target type for class composite */
/* @@? 30:1 Error SyntaxError: Expected ')', got 'while'. */
/* @@? 30:7 Error SyntaxError: Expected '(', got 'identification literal'. */
/* @@? 30:7 Error TypeError: Bad operand type, the types of the operands must be numeric, same enumeration, or boolean type. */
/* @@? 30:13 Error SyntaxError: Expected ')', got '{'. */
/* @@? 32:9 Error SyntaxError: Unexpected token 'let'. */
/* @@? 32:13 Error SyntaxError: Unexpected token 'x'. */
/* @@? 35:5 Error SyntaxError: Illegal 'use strict' directive in function with non-simple parameter list. */
/* @@? 39:5 Error SyntaxError: Unexpected token 'private'. */
/* @@? 39:5 Error SyntaxError: Annotation declaration can not have access modifier. */
/* @@? 39:13 Error SyntaxError: Unexpected token '@'. */
/* @@? 39:14 Error TypeError: Cannot find type 'annotate'. */
/* @@? 43:16 Error SyntaxError: for-in loop variable declaration may not have an initializer. */
/* @@? 43:16 Error SyntaxError: Unexpected token 'in'. */
