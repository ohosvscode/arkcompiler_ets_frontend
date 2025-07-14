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

import {StdDebug} from "std/debug"

type L = StdDebug.Logger
function run_await_chain(len: int): int {
    let buffer: Array<int>
    let capacity: number = 20

    const buf = this.buffer
    const len = buf.length
    let arrayObj: Record<String, int> = {}
    for (let i = 0; i < len; i++) {
        arrayObj[String(i)] = i
    }
}

function main(): int {
    if (run_await_chain(50) != 0) {
        L.logError("await chain test failed");
        return 1;
    }
}

/* @@? 23:17 Error TypeError: Cannot reference 'this' in this context.  */
/* @@? 23:22 Error TypeError: Property 'buffer' does not exist on type 'Error'  */
/* @@? 24:11 Error TypeError: Variable 'len' has already been declared.  */
