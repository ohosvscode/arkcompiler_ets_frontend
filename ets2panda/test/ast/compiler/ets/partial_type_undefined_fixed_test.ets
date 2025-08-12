/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

/*---
desc: Test handling of undefined in mapped generic types (corrected)
name: generics_mapped_undefined1_fixed
---*/

class A {
    value: string;
    constructor(value: string) {
        this.value = value;
    }
}

class B<T extends A | undefined> {
    foo(): Partial<T> {
        return undefined;
    }
}

function main(): void {
    let b = new B<undefined>();
    let result = b.foo();
    assertEQ(result === undefined, true);
}

/* @@? 30:16 Error TypeError: Type 'undefined' is not compatible with the enclosing method's return type 'Partial<T>' */
/* @@? 37:5 Error TypeError: Unresolved reference assertEQ */