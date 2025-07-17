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

type U = TypeA | TypeB;

interface TypeA {
    kind: 'A';
    a: number;
}
interface TypeB {
    kind: 'B';
    b: string;
}

function IfWithString(val: U) {
    return val['kind'] === 'B'
}

(a ? delete arguments==({: false, Float64Array: []}) : [ArrayBuffer[false]])

/* @@? 28:12 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 31:1 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 31:2 Error TypeError: Unresolved reference a */
/* @@? 31:6 Error TypeError: Unresolved reference delete */
/* @@? 31:13 Error SyntaxError: Unexpected token. */
/* @@? 31:13 Error TypeError: Unresolved reference arguments */
/* @@? 31:24 Error TypeError: need to specify target type for class composite */
/* @@? 31:26 Error SyntaxError: Unexpected token. */
/* @@? 31:28 Error SyntaxError: Unexpected token. */
/* @@? 31:54 Error SyntaxError: Unexpected token, expected ')'. */
/* @@? 31:76 Error SyntaxError: Unexpected token ')'. */
