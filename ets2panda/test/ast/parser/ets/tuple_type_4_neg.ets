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


let a: [a0: , a1: number] = [1, 2, 3];

/* @@? 18:9 Error TypeError: Cannot find type 'a0'. */
/* @@? 18:11 Error SyntaxError: Unexpected token, expected ',' or ']'. */
/* @@? 18:11 Error SyntaxError: Unexpected token ':'. */
/* @@? 18:13 Error SyntaxError: Unexpected token ','. */
/* @@? 18:15 Error SyntaxError: Unexpected token 'a1'. */
/* @@? 18:19 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 18:19 Error TypeError: Type name 'number' used in the wrong context */
/* @@? 18:25 Error SyntaxError: Unexpected token ']'. */
