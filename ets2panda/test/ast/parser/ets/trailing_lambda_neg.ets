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

class Animal {
    name: string;
    speak(): void {
        console.log(d${this.name} make a noise.`);
    }
}

/* @@? 19:9 Error TypeError: No matching call signature with trailing lambda */
/* @@? 19:21 Error TypeError: Unresolved reference d$ */
/* @@? 19:23 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 19:35 Error SyntaxError: Unexpected token 'make'. */
/* @@? 19:35 Error TypeError: Unresolved reference make */
/* @@? 19:40 Error SyntaxError: Unexpected token 'a'. */
/* @@? 19:40 Error TypeError: Unresolved reference a */
/* @@? 19:42 Error SyntaxError: Unexpected token 'noise'. */
/* @@? 19:42 Error TypeError: Unresolved reference noise */
/* @@? 19:48 Error SyntaxError: Identifier expected. */
/* @@? 19:48 Error SyntaxError: Identifier expected, got '`'. */
/* @@? 19:49 Error SyntaxError: Unexpected token ')'. */
