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

class DescribableFunction {
    description: string
    /* @@ label */(someArg: number): string {
        return someArg.toString()
    }
}
function doSomething(fn: DescribableFunction) {
    fn(6)
}

/* @@@ label Error Syntax error ESY0016: Unexpected token. */
/* @@? 18:20 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 18:27 Error Syntax error ESY0016: Unexpected token. */
/* @@? 18:29 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 18:35 Error Syntax error ESY0016: Unexpected token. */
/* @@? 18:45 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 19:16 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 19:23 Error Syntax error ESY0016: Unexpected token. */
/* @@? 19:24 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 19:32 Error Syntax error ESY0016: Unexpected token. */
/* @@? 19:33 Error Syntax error ESY0228: Unexpected token, expected ';'. */
/* @@? 21:1 Error Syntax error ESY0227: Unexpected token '}'. */
