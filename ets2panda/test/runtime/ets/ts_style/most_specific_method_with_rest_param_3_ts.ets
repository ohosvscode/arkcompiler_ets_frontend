/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

type B = Object | null;
function foo(...b: B[])
function foo(str: String)

function foo(...args: Any[]): Any {
    if (args.length === 1 && typeof args[0] === 'string') {
        return 2;
    } else if (Array.isArray(args[0]) && args.length === 1) {
        return 1;
    } else if (args.every(arg => arg instanceof B)) {
        return 1;
    } else {
        throw new Error("Invalid arguments");
    }
}

assertEQ(foo(new String()), 2)
