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
    field: int = 5

    constructor(arg: boolean)

    constructor(arg?: int)

    constructor(...args: Any[]): Any {
        if (args.length === 0 || args[0] === undefined) {
            this.field += 20;
        } else {
            if (typeof args[0] === 'boolean') {
            } else {
                this.field += args[0];
                return;
            }
        }
    }
}

class B {
    field: int = 5;

    constructor(arg: boolean)

    constructor(arg: int)

    constructor()

    constructor(...args: Any[]): Any {
        if (args.length === 0) {
            this.field += 15;
            this.field += 30;
            return;
        }

        if (typeof args[0] === 'boolean') {
            return;
        }

        if (typeof args[0] === 'number') {
            this.field += args[0];
            return;
        }
    }

}

function main(): void {
    assertEQ(new A(true).field, 5);  // field = 5
    assertEQ(new A(10).field, 15);   // field = 5 + 10
    assertEQ(new A().field, 25);     // field = 5 + 20

    assertEQ(new B(true).field, 5);  // field = 5
    assertEQ(new B(20).field, 25);   // field = 5 + 20
    assertEQ(new B().field, 50);     // field = 5 + 15 + 30
}
