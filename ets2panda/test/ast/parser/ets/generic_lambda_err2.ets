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

function main() {
    let foo1 = <T>(p: T): T => p;
    foo1("1", 2)
    foo1<int, string>("1", 2)

    let foo2 = <T>(p: T): NonNullable<T> =>p;

    let foo3 = <T, T>(p: T): T => p;

    let foo4 = <T, U>(p: T, q: U): T => p;
    foo4(1)
    foo4<int, string>(1)
    foo4<int, string>(1, 1)
}

/* @@? 17:16 Error Syntax error ESY12842: Generic lambda expressions are not supported. */
/* @@? 18:5 Error Semantic error ESE0289: This expression is not callable. */
/* @@? 19:5 Error Semantic error ESE0289: This expression is not callable. */
/* @@? 21:16 Error Syntax error ESY12842: Generic lambda expressions are not supported. */
/* @@? 23:16 Error Syntax error ESY12842: Generic lambda expressions are not supported. */
/* @@? 25:16 Error Syntax error ESY12842: Generic lambda expressions are not supported. */
/* @@? 26:5 Error Semantic error ESE0289: This expression is not callable. */
/* @@? 27:5 Error Semantic error ESE0289: This expression is not callable. */
/* @@? 28:5 Error Semantic error ESE0289: This expression is not callable. */
