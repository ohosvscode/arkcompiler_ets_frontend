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

function check(test? String): void { }

/* @@? 16:10 Error TypeError: Only abstract or native methods can't have body. */
/* @@? 16:16 Error TypeError: The type of parameter 'test' cannot be inferred */
/* @@? 16:22 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 16:22 Error TypeError: Class name 'String' used in the wrong context */
/* @@? 16:28 Error SyntaxError: Unexpected token ')'. */
/* @@? 16:28 Error SyntaxError: Unexpected token ')'. */
/* @@? 16:28 Error SyntaxError: Unexpected token ')'. */
/* @@? 16:29 Error SyntaxError: Unexpected token ':'. */
/* @@? 16:29 Error SyntaxError: Unexpected token ':'. */
/* @@? 16:31 Error SyntaxError: Unexpected token 'void'. */
/* @@? 16:31 Error SyntaxError: Unexpected token 'void'. */
