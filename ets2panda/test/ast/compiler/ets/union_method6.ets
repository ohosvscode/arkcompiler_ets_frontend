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

class A {
    foo<T, U>(x: T, y: U) {}
}

interface B {
    foo?: () => void;
}

function foo6(x: A | B) {
    if ('foo' in x && x.foo) {
        return;
    }
}

/* @@? 25:15 Error SyntaxError: Expected ')', got 'identification literal'. */
/* @@? 25:15 Error TypeError: Unresolved reference in */
/* @@? 25:18 Error SyntaxError: Unexpected token 'x'. */
/* @@? 25:23 Error TypeError: Member type must be the same for all union objects. */
/* @@? 25:28 Error SyntaxError: Unexpected token ')'. */
/* @@? 25:30 Error SyntaxError: Unexpected token '{'. */
