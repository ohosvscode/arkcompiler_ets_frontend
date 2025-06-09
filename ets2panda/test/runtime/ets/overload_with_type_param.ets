/**
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http: //www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
let res: number
class A<T> {
    public foo(arg: T[]): void {res = 1}
    public foo(arg1: Number): void {res = 2}

    public bar(arg: T): void {res = 3}
    public bar(arg1: number): void {res = 4}
    
    public goo(arg: T): void {res = 5}
    public goo(arg1: T[]): void {res = 6}
    public goo(arg1: A<T>): void {res = 7}

}

function main(): int {
    res = 0
    let a = new A<Number>()
    a.foo([new Number()])
    assertEQ(res, 1)
    a.foo(new Number())
    assertEQ(res, 2)
    a.bar(new Number())
    assertEQ(res, 3)
    a.bar(1.0)
    assertEQ(res, 4)
    a.goo(new Number())
    assertEQ(res, 5)
    a.goo([new Number()])
    assertEQ(res, 6)
    a.goo(a)
    assertEQ(res, 7)

    return 0
}
