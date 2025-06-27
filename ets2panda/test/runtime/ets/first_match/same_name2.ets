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

class C{
    foo(a:number):void{console.log("invoke1")}
}

class D extends C{
    foo(a:number):void{console.log("invoke2")}
    fooString(a:string):void{console.log("invoke3")}
    overload foo{foo,fooString};
}

function main(){
    let d = new D();
    let c:C = d;
    d.foo(1);
    d.foo("abc");
    c.foo(1);
    
    let c2 = new C();
    c2.foo(1)
}
