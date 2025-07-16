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

/**
 * CHAPTER 2.9.6
 * EscapeSequence:
 *     ['"bfnrtv0\\]
 *     | 'x' HexDigit HexDigit
 *     | 'u' HexDigit HexDigit HexDigit HexDigit
 *     | 'u' '{' HexDigit+ '}'
 *     | ~[1-9xu\r\n]
 *     ;
 */

"\/* @@ label */1";
"\/* @@ label1 */2";
"\/* @@ label2 */3";
"\/* @@ label3 */4";
"\/* @@ label4 */5";
"\/* @@ label5 */6";
"\/* @@ label6 */7";
"\/* @@ label7 */8";
"\/* @@ label8 */9";
"\x"/* @@ label9 */;/* @@ label10 */
"\u";
"\\n";/* @@ label11 */
"\\r";/* @@ label12 */
'\1';/* @@ label13 */
'\2';/* @@ label14 */
'\3';/* @@ label15 */
'\4';/* @@ label16 */
'\5';/* @@ label17 */
'\6';/* @@ label18 */
'\7';/* @@ label19 */
'\8';
'\9';
'\x';
'\u';
'\\n';
'\\r';

/* @@@ label Error SyntaxError: Invalid character escape sequence */
/* @@@ label1 Error SyntaxError: Invalid character escape sequence */
/* @@@ label2 Error SyntaxError: Invalid character escape sequence */
/* @@@ label3 Error SyntaxError: Invalid character escape sequence */
/* @@@ label4 Error SyntaxError: Invalid character escape sequence */
/* @@@ label5 Error SyntaxError: Invalid character escape sequence */
/* @@@ label6 Error SyntaxError: Invalid character escape sequence */
/* @@@ label7 Error SyntaxError: Invalid character escape sequence */
/* @@@ label8 Error SyntaxError: Invalid character escape sequence */
/* @@@ label9 Error SyntaxError: Invalid unicode escape sequence */
/* @@@ label10 Error SyntaxError: Newline is not allowed in strings */
/* @@@ label1 Error SyntaxError: Invalid character escape sequence */
/* @@@ label2 Error SyntaxError: Invalid character escape sequence */
/* @@@ label3 Error SyntaxError: Invalid character escape sequence */
/* @@@ label4 Error SyntaxError: Invalid character escape sequence */
/* @@@ label5 Error SyntaxError: Invalid character escape sequence */
/* @@@ label6 Error SyntaxError: Invalid character escape sequence */
/* @@@ label7 Error SyntaxError: Invalid character escape sequence */
/* @@@ label8 Error SyntaxError: Invalid character escape sequence */
/* @@@ label9 Error SyntaxError: Invalid character escape sequence */
