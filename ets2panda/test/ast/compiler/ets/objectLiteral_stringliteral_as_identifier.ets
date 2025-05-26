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

class C {
    field: string = "abc";
}

interface I {
    field: string;
}

function main() {
    let c1: C = { field: "pass" };
    let c2: C = /* @@ label1 */{ "field": "CTE" };

    let i1: I = { field: "pass" };
    let i2: I = /* @@ label2 */{ "field": "CTE" };

    let r1: Record<string, string> = { "field": "pass" };

    testClass(/* @@ label3 */{ "field": "CTE" })
    testInterface(/* @@ label4 */{ "field": "CTE" })
}

function testClass(c: C) { }
function testInterface(i: I) { }

/* @@@ label1 Error TypeError: key in class composite should be identifier. */
/* @@@ label2 Error TypeError: key in class composite should be identifier. */
/* @@@ label3 Error TypeError: key in class composite should be identifier. */
/* @@@ label4 Error TypeError: key in class composite should be identifier. */
