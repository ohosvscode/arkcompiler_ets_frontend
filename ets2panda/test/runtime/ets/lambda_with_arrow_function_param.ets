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

type arrowFuncType1 = (x:number, y:number) => int;
type arrowFuncType2 = (string | (x:number, y:number) => int);
type arrowFuncType3 = (string | arrowFuncType1);

// check arrow function call
let globleVar:int = 0;

function funcArrowParam(func:arrowFuncType1) {
    let a = 1;
    globleVar++;
}

function main(){
    // test arrow function type
    let arrowFunc1 = (func:arrowFuncType1) => {let a = 0;globleVar++;};
    let arrowFunc2 = (func:number | arrowFuncType1) => {let a = 0;globleVar++;};
    let arrowFuncParam:arrowFuncType1 = (x:number, y:number) => {let b = 0;globleVar++;return 1};
    let str:string = "failed";
    // success
    globleVar = 0;
    arrowFunc1(arrowFuncParam);
    assertEQ(globleVar, 1);
    arrowFunc1((x:number, y:number) => {let c = 0;return 1});
    assertEQ(globleVar, 2);
    arrowFunc1((x:number) => {let c = 0;return 1});
    assertEQ(globleVar, 3);

    // test union type
    let arrowFunc3 = (func:number | arrowFuncType2) => {let a = 0;globleVar++;};
    let arrowFunc4 = (func:number | arrowFuncType3) => {let a = 0;globleVar++;};
    // success
    arrowFunc2(arrowFuncParam);
    assertEQ(globleVar, 4);
    arrowFunc2((x:number, y:number) => {let c = 0;return 1});
    assertEQ(globleVar, 5);
    arrowFunc2((x:number) => {let c = 0;return 1});
    assertEQ(globleVar, 6);
    arrowFunc3(arrowFuncParam);
    assertEQ(globleVar, 7);
    arrowFunc3((x:number, y:number) => {let c = 0;return 1});
    assertEQ(globleVar, 8);
    arrowFunc3((x:number) => {let c = 0;return 1});
    assertEQ(globleVar, 9);
    arrowFunc4(arrowFuncParam);
    assertEQ(globleVar, 10);
    arrowFunc4((x:number, y:number) => {let c = 0;return 1});
    assertEQ(globleVar, 11);
    arrowFunc4((x:number) => {let c = 0;return 1});
    assertEQ(globleVar, 12);

    // test type inference
    // success
    funcArrowParam((x:number, y:number) => {let d = 0;return 1});
    assertEQ(globleVar, 13);
    funcArrowParam((x:number) => {let d = 0;return 1});
    assertEQ(globleVar, 14);
}