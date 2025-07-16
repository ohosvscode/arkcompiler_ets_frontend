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

export class A {}

export interface C {}

export function foo1() {}

export {
    A,
    A as AA,
    A as AA,
    C,
    C as CC,
    C as CC,
    foo1,
    foo1 as fun1,
    foo1 as fun1,
}

/* @@? 23:5 Error SyntaxError: Cannot export 'A', it was already exported. */
/* @@? 25:5 Error SyntaxError: The given name 'AA' is already used in another export. */
/* @@? 25:10 Error SyntaxError: The given name 'AA' is already used in another export. */
/* @@? 26:5 Error SyntaxError: Cannot export 'C', it was already exported. */
/* @@? 28:5 Error SyntaxError: The given name 'CC' is already used in another export. */
/* @@? 28:10 Error SyntaxError: The given name 'CC' is already used in another export. */
/* @@? 29:5 Error SyntaxError: Cannot export 'foo1', it was already exported. */
/* @@? 31:5 Error SyntaxError: The given name 'fun1' is already used in another export. */
/* @@? 31:13 Error SyntaxError: The given name 'fun1' is already used in another export. */
