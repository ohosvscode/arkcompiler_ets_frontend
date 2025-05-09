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

interface CC {}
function Bar(a ?: CC | undefined){}

class A {
    public foo() {
        let a = 5;
        Bar() {
            a = 10
        }
        return a;
    }
    public foo1() {
        let a = 5;
        Bar() 
        {
            a = 10
        }
        return a;
    }
}

function main() {
    let a : A = new A();
    assertEQ(a.foo(), 10)
    assertEQ(a.foo1(), 10)
}
