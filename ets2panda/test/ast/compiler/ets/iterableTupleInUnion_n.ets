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

function foo(a: boolean): [number, string] | [number, string, int] | Int[]{
    if (a){
        let tuple2 :[number, string] = [1.0 ,"str"];
        return tuple2;
    }
    let tuple3 :[number, string, int] = [1.0 ,"str",1];
    return tuple3;
}

function main(): void {
    for(let a of foo(true)){
        if(a instanceof Number) {
            assertEQ(a, 1.0);
        }
        if(a instanceof string) {
            assertEQ(a, "str");
        }
        if(a instanceof Int){
            assertTrue(false);
        }
    }
}

/* @@? 26:18 Error TypeError: Union [double, String]|[double, String, int]|Array<Int> contains incompatible types for iteration. */
