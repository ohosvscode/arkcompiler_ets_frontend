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

interface C extends ] {}

interface C extends A B {}

interface C extends {}

class A implements {}

class A implements I; {}

interface I implements A {}

interface I {
    override f(): void {}
// This should be the last test to show the absent of the '}'.


/* @@? 17:21 Error SyntaxError: Unexpected token, expected ','. */
/* @@? 17:21 Error SyntaxError: Identifier expected. */
/* @@? 17:21 Error TypeError: Interface expected here. */
/* @@? 17:23 Error SyntaxError: Identifier expected. */
/* @@? 17:23 Error TypeError: Interface expected here. */
/* @@? 19:1 Error TypeError: Merging declarations is not supported, please keep all definitions of classes, interfaces and enums compact in the codebase! */
/* @@? 19:1 Error TypeError: Variable 'C' has already been declared. */
/* @@? 19:23 Error SyntaxError: Unexpected token, expected ','. */
/* @@? 19:25 Error SyntaxError: Identifier expected. */
/* @@? 21:1 Error TypeError: Variable 'C' has already been declared. */
/* @@? 21:1 Error TypeError: Merging declarations is not supported, please keep all definitions of classes, interfaces and enums compact in the codebase! */
/* @@? 21:21 Error SyntaxError: Identifier expected. */
/* @@? 23:20 Error SyntaxError: Implements clause can not be empty. */
/* @@? 25:7 Error TypeError: Variable 'A' has already been declared. */
/* @@? 25:7 Error TypeError: Merging declarations is not supported, please keep all definitions of classes, interfaces and enums compact in the codebase! */
/* @@? 25:21 Error SyntaxError: Expected '{', got ','. */
/* @@? 25:21 Error SyntaxError: Unexpected token, expected ','. */
/* @@? 25:23 Error SyntaxError: Unexpected token '{'. */
/* @@? 27:13 Error SyntaxError: Interface declaration cannot have 'implements' clause. */
/* @@? 29:1 Error TypeError: Variable 'I' has already been declared. */
/* @@? 29:1 Error TypeError: Merging declarations is not supported, please keep all definitions of classes, interfaces and enums compact in the codebase! */
/* @@? 30:5 Error SyntaxError: 'override' modifier cannot appear in interfaces. */
/* @@? 57:1 Error SyntaxError: Unexpected token, expected '}'. */
