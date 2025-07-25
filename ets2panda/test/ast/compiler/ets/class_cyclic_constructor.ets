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
    public x : int;

    public constructor() {
        this(5);
    }

    public constructor(
        let tuple: {{c.to_type}} = {{caches.value}};
        let a : A = new A(...tuple);
        let method_result = A.bar(...tuple);
    ) {
        this.x = a;
    }
}

/* @@? 24:9 Error Syntax error ESY0000: Unexpected token, expected an identifier. */
