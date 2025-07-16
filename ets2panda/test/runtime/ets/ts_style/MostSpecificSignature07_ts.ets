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

function main(): void {
    assertEQ(foo("1"), 3);
}

class A { }
class B { }

function foo(x: string, y?: A)
function foo(x: string, y?: B)
function foo(x: string)

function foo(...args: Any[]): Any {
    if (args.length === 1 && typeof args[0] === 'string') {
        return 3;
    } else if (args.length === 2) {
        if (args[1] instanceof A) {
            return 1;
        }
        if (args[1] instanceof B) {
            return 2;
        }
    }
}

