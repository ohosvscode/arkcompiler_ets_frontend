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
    static $_invoke()
    static $_invoke(p: string)

    static $_invoke(...args: Any[]): Any {
        if (args.length === 0) {
            return C('abc');  // Assuming C is a defined function
        } else if (args.length === 1 && typeof args[0] === 'string') {
            return args[0];
        }
        throw new Error("Invalid arguments");
}
}

function main(): int {
    if (C() != 'abc') return 1
    return 0
}
