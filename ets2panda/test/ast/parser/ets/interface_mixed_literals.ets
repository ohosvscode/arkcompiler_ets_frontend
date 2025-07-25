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

 declare interface Z {
    [name: string]: string;
    [456: number]: boolean;
}

/* @@? 17:12 Error SyntaxError: Index type must be number in index signature. */
/* @@? 18:5 Error TypeError: Duplicate index signature in interface */
/* @@? 18:6 Error SyntaxError: Unexpected token '456'. */
/* @@? 18:17 Error SyntaxError: Index type expected in index signature. */
/* @@? 18:18 Error SyntaxError: Index type must be number in index signature. */
/* @@? 18:20 Error SyntaxError: ] expected in index signature. */
/* @@? 18:27 Error SyntaxError: An index signature must have a type annotation. */
/* @@? 19:1 Error SyntaxError: Return type of index signature from exported class or interface need to be identifier. */
/* @@? 19:2 Error SyntaxError: Unexpected token, expected '}'. */

