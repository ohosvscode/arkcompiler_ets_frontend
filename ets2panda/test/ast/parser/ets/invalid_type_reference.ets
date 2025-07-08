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

const o: Record<number, (x: string) => number> = {
    [((): number => +("foo"))()]: function (y: string): number {
        return y.length;
    },
    [((): number => +("bar"))()]: (y: string): number => y.length
};

/* @@? 17:21 Error TypeError: Wrong operand type for unary expression */
/* @@? 17:35 Error SyntaxError: Unexpected token 'function'. */
/* @@? 17:46 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 17:46 Error SyntaxError: Unexpected token. */
/* @@? 17:48 Error TypeError: Type 'String' is not compatible with type 'Double' at index 1 */
/* @@? 17:48 Error TypeError: Type name 'string' used in the wrong context */
/* @@? 17:54 Error SyntaxError: Unexpected token, expected ':'. */
/* @@? 17:55 Error SyntaxError: Unexpected token ':'. */
/* @@? 17:57 Error SyntaxError: Unexpected token. */
/* @@? 18:9 Error SyntaxError: return keyword should be used in function body. */
/* @@? 18:16 Error TypeError: All return statements in the function should be empty or have a value. */
/* @@? 18:16 Error TypeError: Unresolved reference y */
/* @@? 19:5 Error SyntaxError: Unexpected token '}'. */
/* @@? 19:6 Error SyntaxError: Unexpected token ','. */
/* @@? 19:6 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 20:21 Error TypeError: Wrong operand type for unary expression */
/* @@? 20:33 Error SyntaxError: Unexpected token ':'. */
/* @@? 20:37 Error SyntaxError: Unexpected token ':'. */
/* @@? 20:37 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 20:37 Error SyntaxError: Unexpected token ':'. */
/* @@? 20:39 Error SyntaxError: Unexpected token 'string'. */
/* @@? 20:39 Error TypeError: Type name 'string' used in the wrong context */
/* @@? 20:45 Error SyntaxError: Unexpected token ')'. */
/* @@? 20:46 Error SyntaxError: Unexpected token ':'. */
/* @@? 20:48 Error SyntaxError: Unexpected token 'number'. */
/* @@? 20:48 Error TypeError: The type of parameter 'number' cannot be inferred */
/* @@? 21:1 Error SyntaxError: Unexpected token '}'. */
