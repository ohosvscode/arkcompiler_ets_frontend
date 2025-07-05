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

class B< {}

A<, = string | B<A<,> 
const :  = {
    e: 'B'
}

/* @@? 16:10 Error SyntaxError: Identifier expected, got '{'. */
/* @@? 16:11 Error SyntaxError: Unexpected token, expected '>'. */
/* @@? 18:1 Error SyntaxError: Expected '{', got 'identification literal'. */
/* @@? 18:2 Error SyntaxError: Unexpected token '<'. */
/* @@? 18:3 Error SyntaxError: Unexpected token ','. */
/* @@? 18:5 Error SyntaxError: Unexpected token '='. */
/* @@? 18:13 Error SyntaxError: Field type annotation expected. */
/* @@? 18:14 Error SyntaxError: Unexpected token '|'. */
/* @@? 18:17 Error TypeError: Only abstract or native methods can't have body. */
/* @@? 18:19 Error SyntaxError: Unexpected token, expected '>'. */
/* @@? 18:20 Error SyntaxError: Unexpected token, expected '('. */
/* @@? 18:21 Error SyntaxError: Unexpected token, expected an identifier. */
/* @@? 18:21 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 18:21 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 18:21 Error SyntaxError: Unexpected token '>'. */
/* @@? 19:1 Error SyntaxError: Unexpected token 'const'. */
/* @@? 19:7 Error SyntaxError: Unexpected token ':'. */
/* @@? 19:10 Error SyntaxError: Unexpected token '='. */
/* @@? 19:12 Error SyntaxError: Unexpected token '{'. */
