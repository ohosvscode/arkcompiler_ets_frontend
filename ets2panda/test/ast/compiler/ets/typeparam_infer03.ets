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

class A<T> { }

function foo1<U>(v: () => U | A<U>): A<U> {
    return new A<U>()
}

function foo2<U>(v: () => U | A<U>): A<U> {
    return new A<U>()
}

function main() {
    let a1: A<string> = foo1(() => new A<string>)
    let a2: A<string> = foo2(() => new A<string>)
}
