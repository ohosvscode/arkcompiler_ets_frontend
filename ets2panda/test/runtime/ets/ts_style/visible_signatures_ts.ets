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

class A {
    foo(a: Long): Int
    private foo(a: Int): Int

    foo(...args: Any[]): Any {
        if (args.length === 1) {
            if (args[0] instanceof Long) {
                return 1;
            } else if (args[0] instanceof Int) {
                return 0;
            }
        }
    }

    foo2(a: Int): Int
    private foo2(a: Long): Int

    foo2(...args: Any[]): Any {
        if (args.length === 1) {
            if (args[0] instanceof Int) {
                return 1;
            } else if (args[0] instanceof Long) {
                return 0;
            }
        }
    }

    foo3(a: Long): Int
    private foo3(a: Int): Int

    foo3(...args: Any[]): Any {
        if (args.length === 1) {
            if (args[0] instanceof Long) {
                return 1;
            } else if (args[0] instanceof Int) {
                return 0;
            }
        }
    }

    foo4(a: Int): Int
    protected foo4(a: Long): Int

    foo4(...args: Any[]): Any {
        if (args.length === 1) {
            if (args[0] instanceof Int) {
                return 1;
            } else if (args[0] instanceof Long) {
                return 0;
            }
        }
    }
}

function main(): void {
    assertEQ(new A().foo(3), 1)
    assertEQ(new A().foo2(3), 1)
    assertEQ(new A().foo3(3), 1)
    assertEQ(new A().foo4(3), 1)
}
