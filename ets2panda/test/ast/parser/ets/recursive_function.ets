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

// this case is from fuzzer.
function foo() {
    foo()/* @@ label */e/* @@ label2 */{
    return;
}

/* @@@ label Error SyntaxError: Unexpected token 'e'. */
/* @@@ label Error TypeError: Unresolved reference e  */
/* @@@ label2 Error SyntaxError: Unexpected token '{'. */
/* @@? 26:1 Error SyntaxError: Expected '}', got 'end of stream'. */
