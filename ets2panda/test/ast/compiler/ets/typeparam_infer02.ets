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

function foo1<U>(v: A<U> | U): A<U> {
    return new A<U>()
}

function foo2<U>(v: A<A<U>> | A<U> | U): A<U> {
    return new A<U>()
}

function foo3<U>(v: FixedArray<U> | U): A<U> {
    return new A<U>()
}

function foo4<U>(v: FixedArray<FixedArray<U>> | FixedArray<U> | U): A<U> {
    return new A<U>()
}

function foo5<U>(v: U[] | U): A<U> {
    return new A<U>()
}

function foo6<U>(v: U[][] | U[] | U): A<U> {
    return new A<U>()
}

function main() {
    let a1: A<string> = foo1(new A<string>)
    let a2: A<A<string>> = foo1(new A<A<string>>)
    let a3: A<string> = foo2(new A<string>)
    let a4: A<string> = foo2(new A<A<string>>)

    let arr1: FixedArray<Number> = [1, 2, 3, 4]
    let arr2: FixedArray<FixedArray<Number>> = [[1, 2]]
    let a5: A<Number> = foo3(arr1)
    let a6: A<FixedArray<Number>> = foo3(arr2)
    let a7: A<Number> = foo4(arr1)
    let a8: A<Number> = foo4(arr2)

    let arr3:Number[] = [1, 2, 3, 4]
    let arr4:Number[][] = [[1, 2]]
    let a9: A<Number> = foo5(arr3)
    let a10: A<Number[]> = foo5(arr4)
    let a11: A<Number> = foo6(arr3)
    let a12: A<Number> = foo6(arr4)
}
