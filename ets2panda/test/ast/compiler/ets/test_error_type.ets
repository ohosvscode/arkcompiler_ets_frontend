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

type itfun = (() => void) | (() => Promise<void>) | ((done: () => void) => void);
let hy = (desc: string, in: int, func: itfun) => {
    return "a";
}

function test() {
    hy("aaa", 15, (): => void {
        let a = "big";
    });
}

/* @@? 22:5 Error TypeError: No matching call signature for ("aaa", Int, () => *ERROR_TYPE*) */
/* @@? 22:19 Error TypeError: Type '() => *ERROR_TYPE*' is not compatible with type '() => Promise<void>|(done: () => void) => void' at index 3 */
/* @@? 22:23 Error SyntaxError: Invalid Type. */
/* @@? 22:26 Error SyntaxError: Unexpected token 'void'. */
/* @@? 22:31 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 24:6 Error SyntaxError: Unexpected token ')'. */
