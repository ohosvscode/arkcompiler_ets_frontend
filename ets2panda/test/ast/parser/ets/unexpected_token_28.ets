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

interface A {}
interface B {}
interface C extends A, B [}

/* @@? 19:26 Error SyntaxError: Unexpected token, expected ','. */
/* @@? 19:27 Error SyntaxError: Identifier expected. */
/* @@? 19:27 Error SyntaxError: Unexpected token, expected ','. */
/* @@? 19:27 Error TypeError: Interface expected here. */
/* @@? 29:1 Error SyntaxError: Identifier expected. */
/* @@? 29:1 Error SyntaxError: Unexpected token, expected '{'. */
/* @@? 29:1 Error SyntaxError: Unexpected token, expected '}'. */
/* @@? 29:1 Error TypeError: Interface expected here. */
