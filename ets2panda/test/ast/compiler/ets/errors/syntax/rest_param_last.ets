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

let lam = (...num: number[]/* @@ label1 */, /* @@ label2 */p/* @@ label3 */: /* @@ label4 */string = "default"/* @@ label5 */)  /* @@ label6 */=> {}

/* @@@ label1 Error SyntaxError: Rest parameter must be the last formal parameter.*/
/* @@@ label2 Error SyntaxError: Expected '=>', got 'identification literal'. */
/* @@@ label2 Error TypeError: Unresolved reference p */
/* @@@ label3 Error SyntaxError: Unexpected token ':'. */
/* @@@ label3 Error SyntaxError: Unexpected token ':'. */
/* @@@ label3 Error SyntaxError: Unexpected token ':'. */
/* @@@ label4 Error TypeError: Type name 'string' used in the wrong context  */
/* @@@ label5 Error SyntaxError: Unexpected token ')'. */
/* @@@ label5 Error SyntaxError: Unexpected token ')'. */
/* @@@ label5 Error SyntaxError: Unexpected token ')'. */
/* @@@ label6 Error SyntaxError: Unexpected token '=>'. */
/* @@@ label6 Error SyntaxError: Unexpected token '=>'. */
