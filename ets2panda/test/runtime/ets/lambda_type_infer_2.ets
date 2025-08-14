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

type Callback<T1,T2,R = void> = (a:T1,b:T2)=>R;

let testString = ""

class A{
    foo(fun:((a:number,b:number)=>void)|undefined){
        fun?.(1,2)
    }
}

function foo(fun:((a:number,b:number,c:number)=>void)|undefined){
    fun?.(1,2,3)
}

function foo2(fun:Callback<number,number>|undefined){
    fun?.(1,2)
}

function main(){
    foo((a:number,b:number,c:number)=>{testString = "invoke1"})
    arktest.assertEQ(testString,"invoke1")
    foo((a:number,b,c:number)=>{testString = "invoke2"})
    arktest.assertEQ(testString,"invoke2")
    foo((a:number,b)=>{testString = "invoke3"})
    arktest.assertEQ(testString,"invoke3")
    foo((a)=>{testString = "invoke4"})
    arktest.assertEQ(testString,"invoke4")
    foo(()=>{testString = "invoke5"})
    arktest.assertEQ(testString,"invoke5")


    foo2((a:number,b:number)=>{testString = "callback_invoke1"})
    arktest.assertEQ(testString,"callback_invoke1")
    foo2((a:number,b)=>{testString = "callback_invoke2"})
    arktest.assertEQ(testString,"callback_invoke2")
    foo2((a)=>{testString = "callback_invoke3"})
    arktest.assertEQ(testString,"callback_invoke3")
    foo2(()=>{testString = "callback_invoke4"})
    arktest.assertEQ(testString,"callback_invoke4")

    let a = new A();
    a.foo((a:number,b:number)=>{testString = "method_invoke1"})
    arktest.assertEQ(testString,"method_invoke1")
    a.foo((a:number,b)=>{testString = "method_invoke2"})
    arktest.assertEQ(testString,"method_invoke2")
    a.foo((a:number)=>{testString = "method_invoke3"})
    arktest.assertEQ(testString,"method_invoke3")
    a.foo(()=>{testString = "method_invoke4"})
    arktest.assertEQ(testString,"method_invoke4")
}
  