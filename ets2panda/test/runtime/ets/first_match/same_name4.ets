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


interface I{
    foo(a:number):void{console.log("invoke1")}
}

interface J extends I{
    fooString(a:string):void
    overload foo{foo,fooString}
}

class C implements I{
    foo(a:number):void{console.log("invoke2")}
    fooString(a:string):void{console.log("invoke3")}
    overload foo{foo,fooString}
}

function foo(param:J){
    param.foo(1);
    param.foo("abc")
}

function main(){
    let c = new C();
    c.foo(1);
    c.foo("abc");
}
