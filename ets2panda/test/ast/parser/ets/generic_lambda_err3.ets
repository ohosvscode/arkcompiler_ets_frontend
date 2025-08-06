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


let foo1 = <T>
let foo2 = <T>()
let foo3 = <T>;
let foo4 = <T>();
function main() {
    let foo5 = <T>
    let foo6 = <T>()
}

/* @@? 17:12 Error Syntax error ESY178094: Type cast syntax '<type>' is not supported, please use 'as' keyword instead */
/* @@? 18:1 Error Syntax error ESY0227: Unexpected token 'let'. */
/* @@? 18:5 Error Syntax error ESY0227: Unexpected token 'foo2'. */
/* @@? 18:5 Error Semantic error ESE0143: Unresolved reference foo2 */
/* @@? 18:12 Error Syntax error ESY178094: Type cast syntax '<type>' is not supported, please use 'as' keyword instead */
/* @@? 18:16 Error Syntax error ESY0227: Unexpected token ')'. */
/* @@? 19:1 Error Syntax error ESY0228: Unexpected token, expected ')'. */
/* @@? 19:5 Error Syntax error ESY0227: Unexpected token 'foo3'. */
/* @@? 19:5 Error Semantic error ESE0143: Unresolved reference foo3 */
/* @@? 19:12 Error Syntax error ESY178094: Type cast syntax '<type>' is not supported, please use 'as' keyword instead */
/* @@? 19:15 Error Syntax error ESY0227: Unexpected token ';'. */
/* @@? 20:12 Error Syntax error ESY178094: Type cast syntax '<type>' is not supported, please use 'as' keyword instead */
/* @@? 20:16 Error Syntax error ESY0227: Unexpected token ')'. */
/* @@? 20:17 Error Syntax error ESY0228: Unexpected token, expected ')'. */
/* @@? 22:16 Error Syntax error ESY178094: Type cast syntax '<type>' is not supported, please use 'as' keyword instead */
/* @@? 23:5 Error Syntax error ESY0227: Unexpected token 'let'. */
/* @@? 23:9 Error Syntax error ESY0227: Unexpected token 'foo6'. */
/* @@? 23:9 Error Semantic error ESE0143: Unresolved reference foo6 */
/* @@? 23:16 Error Syntax error ESY178094: Type cast syntax '<type>' is not supported, please use 'as' keyword instead */
/* @@? 23:20 Error Syntax error ESY0227: Unexpected token ')'. */
/* @@? 24:1 Error Syntax error ESY0228: Unexpected token, expected ')'. */
/* @@? 48:1 Error Syntax error ESY0230: Expected '}', got 'end of stream'. */
