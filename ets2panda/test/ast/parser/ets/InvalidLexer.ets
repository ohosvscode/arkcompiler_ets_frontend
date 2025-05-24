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

const s1 = "tes
t"

'\xA0\x66\x21\xY0'

const badBin = 0bF0011101

0x0D00__0000

0o251042_

const �n1 = 0

undef\u0xFF00\ned

const c1 = c''
const c3 = c'
const c2 = c'😀'

const f1 = 1.00000000f1

const f2 = 1.444444d444n

'\u{43G}'

4.34e-1b0

199__444440000

0x291n

-1000000b

`\251`

const o1 = 0o0008

\U4444

const n2 = 0134
const n2 = 0999
const n3 = 0_01

const n4 = 0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
const n5 = 02n

#

/* @@? 17:16 Error SyntaxError: Newline is not allowed in strings  */
/* @@? 17:16 Error SyntaxError: Unexpected token 'identification literal'.  */
/* @@? 17:16 Error SyntaxError: Unexpected token 'string literal'.  */
/* @@? 18:3 Error SyntaxError: Invalid unicode escape sequence  */
/* @@? 20:19 Error SyntaxError: Invalid digit  */
/* @@? 20:19 Error SyntaxError: Invalid numeric literal  */
/* @@? 20:19 Error SyntaxError: Unexpected token 'identification literal'.  */
/* @@? 22:26 Error SyntaxError: Invalid numeric separator  */
/* @@? 24:13 Error SyntaxError: Numeric separators are not allowed at the end of numeric literals  */
/* @@? 24:13 Error SyntaxError: Invalid numeric literal  */
/* @@? 24:13 Error SyntaxError: Unexpected token 'identification literal'.  */
/* @@? 26:10 Error SyntaxError: Expected an identifier  */
/* @@? 28:14 Error SyntaxError: Invalid unicode escape sequence  */
/* @@? 28:14 Error SyntaxError: Invalid identifier part  */
/* @@? 30:18 Error SyntaxError: Invalid character literal  */
/* @@? 31:1 Error SyntaxError: Unterminated character literal  */
/* @@? 31:1 Error SyntaxError: Unexpected token 'identification literal'.  */
/* @@? 31:1 Error SyntaxError: Unsupported character literal  */
/* @@? 33:14 Error SyntaxError: Invalid numeric literal  */
/* @@? 35:1 Error SyntaxError: Invalid numeric literal  */
/* @@? 35:1 Error SyntaxError: Unexpected token 'identification literal'.  */
/* @@? 37:1 Error SyntaxError: Invalid unicode escape sequence  */
/* @@? 39:1 Error SyntaxError: Invalid numeric literal  */
/* @@? 39:1 Error SyntaxError: Unexpected token 'identification literal'.  */
/* @@? 41:1 Error SyntaxError: Invalid numeric separator  */
/* @@? 43:1 Error SyntaxError: Invalid BigInt number  */
/* @@? 45:1 Error SyntaxError: Invalid numeric literal  */
/* @@? 45:1 Error SyntaxError: Unexpected token 'identification literal'.  */
/* @@? 47:1 Error SyntaxError: Invalid character escape sequence  */
/* @@? 47:1 Error SyntaxError: Octal escape sequences are not allowed in template strings  */
/* @@? 49:1 Error SyntaxError: Invalid octal digit  */
/* @@? 49:1 Error SyntaxError: Invalid numeric literal  */
/* @@? 49:1 Error SyntaxError: Unexpected token 'number literal'.  */
/* @@? 51:1 Error SyntaxError: Invalid character  */
/* @@? 51:1 Error SyntaxError: Unexpected token 'identification literal'.  */
/* @@? 53:1 Error SyntaxError: Implicit octal literal not allowed  */
/* @@? 54:7 Error SyntaxError: NonOctalDecimalIntegerLiteral is not enabled in strict mode code  */
/* @@? 55:1 Error SyntaxError: Numeric separator '_' is not allowed in numbers that start with '0'.  */
/* @@? 57:16 Error SyntaxError: Number is too large  */
/* @@? 57:16 Error SyntaxError: Unexpected token 'identification literal'.  */
/* @@? 58:16 Error SyntaxError: Implicit octal literal not allowed  */
/* @@? 58:16 Error SyntaxError: Invalid BigInt number  */
/* @@? 60:60 Error SyntaxError: Unexpected token '#'.  */

/* @@? 30:18 Error TypeError: Unresolved reference c'' */
/* @@? 31:1 Error TypeError: Unresolved reference c'
const */
/* @@? 17:16 Error TypeError: Unresolved reference t */
/* @@? 20:19 Error TypeError: Unresolved reference F0011101 */
/* @@? 24:13 Error TypeError: Unresolved reference _ */
/* @@? 28:14 Error TypeError: Unresolved reference undef����FF00����ned */
/* @@? 31:1 Error TypeError: Unresolved reference c2 */
/* @@? 35:1 Error TypeError: Unresolved reference d444n */
/* @@? 39:1 Error TypeError: Unresolved reference b0 */
/* @@? 43:1 Error TypeError: Bad operand type, the types of the operands must be numeric type, enum or String. */
/* @@? 45:1 Error TypeError: Unresolved reference b */
/* @@? 47:1 Error TypeError: Invalid string template expression */
/* @@? 51:1 Error TypeError: Unresolved reference U4444 */
/* @@? 57:16 Error TypeError: Unresolved reference FFFFFFFFFFFFFFFFFFFFFFFFFFFFFF */
