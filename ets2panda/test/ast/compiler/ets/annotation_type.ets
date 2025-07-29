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

@interface MyValue {
    siz([1, 2, 3])

class A {
    @MyValue([1, 2, 3])
    foo() {}
}

@MyValue([1, 2, 3])
function globalFunc() {}

function main(){}unction main()

/* @@? 17:8 Error SyntaxError: Missing type annotation for property 'siz'. */
/* @@? 17:8 Error SyntaxError: Annotation can not have method as property. */
/* @@? 17:8 Error SyntaxError: Identifier expected, got '('. */
/* @@? 17:10 Error SyntaxError: Identifier expected, got '['. */
/* @@? 17:11 Error SyntaxError: Identifier expected, got ','. */
/* @@? 17:13 Error SyntaxError: Identifier expected, got 'number literal'. */
/* @@? 17:14 Error SyntaxError: Identifier expected, got ','. */
/* @@? 17:16 Error SyntaxError: Identifier expected, got 'number literal'. */
/* @@? 17:17 Error SyntaxError: Identifier expected, got ']'. */
/* @@? 17:18 Error SyntaxError: Identifier expected, got ')'. */
/* @@? 19:1 Error SyntaxError: Identifier expected, got 'class'. */
/* @@? 19:9 Error SyntaxError: Missing type annotation for property 'A'. */
/* @@? 19:9 Error SyntaxError: Identifier expected, got '{'. */
/* @@? 20:5 Error SyntaxError: Identifier expected, got '@'. */
/* @@? 20:13 Error SyntaxError: Annotation can not have method as property. */
/* @@? 20:13 Error SyntaxError: Missing type annotation for property 'MyValue'. */
/* @@? 20:13 Error SyntaxError: Identifier expected, got '('. */
/* @@? 20:15 Error SyntaxError: Identifier expected, got '['. */
/* @@? 20:16 Error SyntaxError: Identifier expected, got ','. */
/* @@? 20:18 Error SyntaxError: Identifier expected, got 'number literal'. */
/* @@? 20:19 Error SyntaxError: Identifier expected, got ','. */
/* @@? 20:21 Error SyntaxError: Identifier expected, got 'number literal'. */
/* @@? 20:22 Error SyntaxError: Identifier expected, got ']'. */
/* @@? 20:23 Error SyntaxError: Identifier expected, got ')'. */
/* @@? 21:8 Error SyntaxError: Annotation can not have method as property. */
/* @@? 21:8 Error SyntaxError: Identifier expected, got '('. */
/* @@? 21:8 Error SyntaxError: Missing type annotation for property 'foo'. */
/* @@? 21:9 Error SyntaxError: Identifier expected, got ')'. */
/* @@? 21:11 Error SyntaxError: Identifier expected, got '{'. */
/* @@? 21:12 Error SyntaxError: Identifier expected, got '}'. */
/* @@? 22:1 Error SyntaxError: Unexpected token '}'. */
/* @@? 24:2 Error TypeError: Annotation 'MyValue' requires multiple fields to be specified. */
/* @@? 24:10 Error TypeError: Invalid annotation field type. Only numeric, boolean, string, enum, or arrays of these types are permitted for annotation fields. */
/* @@? 27:18 Error TypeError: Unresolved reference unction */
/* @@? 27:26 Error SyntaxError: Unexpected token 'main'. */
