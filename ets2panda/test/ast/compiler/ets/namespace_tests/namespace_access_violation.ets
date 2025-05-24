"use static"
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

namespace MySpace {
    let privateVariable = 123;

    function foo(){}

    interface myInterface{}

    class innerClass implements myInterface{} //ok visible

    enum Color{RED, BLUE, GREEN}

    @interface Anno{
        color :Color
    }

    console.log(privateVariable) //ok visible
    new innerClass() //ok visible
    
    @Anno(Color.RED)  //ok visible
    class C{
        static a:int = 1
    }

    foo()  //ok visible
}

class A implements MySpace.myInterface{} // CTE

new MySpace.innerClass()  // CTE

@MySpace.Anno(MySpace.Color.RED) // CTE
class C{}

MySpace.privateVariable = 456; // CTE

MySpace.foo()  // CTE

new MySpace.C() // CTE

let a = new Array<MySpace.C>() // CTE

MySpace.C.a // CTE

/* @@? 56:27 Error TypeError: 'C' is not exported in 'MySpace'  */
/* @@? 45:13 Error TypeError: 'innerClass' is not exported in 'MySpace'  */
/* @@? 50:9 Error TypeError: 'privateVariable' is not exported in 'MySpace'  */
/* @@? 52:9 Error TypeError: 'foo' is not exported in 'MySpace'  */
/* @@? 54:13 Error TypeError: 'C' is not exported in 'MySpace'  */
/* @@? 58:9 Error TypeError: 'C' is not exported in 'MySpace'  */
/* @@? 43:28 Error TypeError: 'myInterface' is not exported in 'MySpace'  */
/* @@? 47:10 Error TypeError: 'Anno' is not exported in 'MySpace'  */
/* @@? 47:23 Error TypeError: 'Color' is not exported in 'MySpace'  */