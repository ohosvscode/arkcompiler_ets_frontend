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

function foo(fun:((a:number,b:number)=>void)|undefined){}
function foo2(fun:Callback<number,number>|undefined){}

foo((a:string,b:number)=>{})
foo((a:number,b:string)=>{})
foo((a:string)=>{})
foo(():string=>{return "abc"})

foo2((a:string,b:number)=>{})
foo2((a:number,b:string)=>{})
foo2((a:string)=>{})
foo2(():string=>{return "abc"})

/* @@? 21:5 Error TypeError: Type '(a: String, b: Double) => void' is not compatible with type '(a: Double, b: Double) => void|undefined' at index 1 */
/* @@? 22:5 Error TypeError: Type '(a: Double, b: String) => void' is not compatible with type '(a: Double, b: Double) => void|undefined' at index 1 */
/* @@? 23:5 Error TypeError: Type '(a: String) => void' is not compatible with type '(a: Double, b: Double) => void|undefined' at index 1 */
/* @@? 24:5 Error TypeError: Type '() => String' is not compatible with type '(a: Double, b: Double) => void|undefined' at index 1 */
/* @@? 26:6 Error TypeError: Type '(a: String, b: Double) => void' is not compatible with type '(a: Double, b: Double) => void|undefined' at index 1 */
/* @@? 27:6 Error TypeError: Type '(a: Double, b: String) => void' is not compatible with type '(a: Double, b: Double) => void|undefined' at index 1 */
/* @@? 28:6 Error TypeError: Type '(a: String) => void' is not compatible with type '(a: Double, b: Double) => void|undefined' at index 1 */
/* @@? 29:6 Error TypeError: Type '() => String' is not compatible with type '(a: Double, b: Double) => void|undefined' at index 1 */
