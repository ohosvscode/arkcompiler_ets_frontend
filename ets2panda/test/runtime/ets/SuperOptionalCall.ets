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

let called: boolean = false

class A {
    a: number = 5;
}

class Base {
    method(): void {
        called = true;
    }
    method1(): A {
        return new A();
    }
}

class Foo extends Base {
    method(): void {
        super.method?.();
    }
    method1(): A {
        assertEQ(super.method1?.()?.a, 5);
        assertEQ(super.method1?.().a, 5);
        assertEQ(super.method1()?.a, 5);
        return new A();
    }
}

function main(): void {
    const foo = new Foo();
    foo.method();
    assertEQ(called, true);
    foo.method1();
}
