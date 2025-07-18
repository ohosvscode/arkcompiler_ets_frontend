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
 
type T1 = string | long | int | double
function test_T1(xxxx : T1, index : int) : void{
    if (xxxx instanceof int) {
        arktest.assertEQ(1, index,  "instanceof int")
    } else if (xxxx instanceof double) {
        arktest.assertEQ(2, index,  "instanceof double")
    } else if (xxxx instanceof number) {
        arktest.assertEQ(3, index,  "instanceof number")
    } else if (xxxx instanceof string) {
        arktest.assertEQ(4, index,  "instanceof string")
    } else if (xxxx instanceof long){
        arktest.assertEQ(5, index,  "instanceof long")
    }
}

type T2 = string | number
function test_T2(xxxx : T2, index : int) : void{
    if (xxxx instanceof int) {
        arktest.assertEQ(1, index,  "instanceof int")
    } else if (xxxx instanceof number) {
        arktest.assertEQ(2, index,  "instanceof number")
    } else if (xxxx instanceof string) {
        arktest.assertEQ(3, index,  "instanceof string")
    } else if (xxxx instanceof object) {
        arktest.assertEQ(4, index,  "instanceof object")
    }
}

class A {}
class B {}
class A1 extends A {}

type T3 = A | B | string
function test_T3(xxxx : T3, index : int) : void{
    if (xxxx instanceof B) {
        arktest.assertEQ(1, index,  "instanceof B")
    } else if (xxxx instanceof A1) {
        arktest.assertEQ(2, index,  "instanceof A1")
    } else if (xxxx instanceof A) {
        arktest.assertEQ(3, index,  "instanceof A")
    } else if (xxxx instanceof string) {
        arktest.assertEQ(4, index,  "instanceof string")
    }
}

function main():void {
    let  v1 : int = 32;
    test_T1(v1, 1)
    let  v2 : long = 100;
    test_T1(v2, 5)
    let  v3 : double = 0.5;
    test_T1(v3, 2)
    let  v4 : string = "wwwwwww";
    test_T1(v4, 4)

    test_T2(33343, 2)
    test_T2(0.6, 2)
    test_T2("eeeeeeee", 3)

    let a : A = new A()
    let b : B = new B()
    let c : A1 = new A1()
    test_T3(a, 3)
    test_T3(b, 1)
    test_T3(c, 2)
    test_T3("sssssssss", 4)
}
