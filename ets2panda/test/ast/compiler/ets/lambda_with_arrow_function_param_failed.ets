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
type arrowFuncType2 = (boolean | (x:number, y:number) => int);
type arrowFuncType3 = (boolean | arrowFuncType1);

function funcArrowParam(func:arrowFuncType1) {
    let a = 1;
}

function main(){
    // test arrow function type
    let arrowFunc1 = (func:arrowFuncType1) => {let a = 0};
    let arrowFunc2 = (func:number | arrowFuncType1) => {let a = 0};
    let arrowFuncParam:arrowFuncType1 = (x:number, y:number) => {let b = 0;return 1};
    let str:string = "failed";
    // success
    arrowFunc1(arrowFuncParam);
    arrowFunc1((x:number, y:number) => {let c = 0;return 1});
    arrowFunc1((x:number) => {let c = 0;return 1});
    // failed
    arrowFunc1((x:number, y:number, z:number) => {let c = 0;return 1});
    arrowFunc1(str);

    // test union type
    let arrowFunc3 = (func:number | arrowFuncType2) => {let a = 0};
    let arrowFunc4 = (func:number | arrowFuncType3) => {let a = 0};
    // success
    arrowFunc2(arrowFuncParam);
    arrowFunc2((x:number, y:number) => {let c = 0;return 1});
    arrowFunc2((x:number) => {let c = 0;return 1});
    arrowFunc3(arrowFuncParam);
    arrowFunc3((x:number, y:number) => {let c = 0;return 1});
    arrowFunc3((x:number) => {let c = 0;return 1});
    arrowFunc4(arrowFuncParam);
    arrowFunc4((x:number, y:number) => {let c = 0;return 1});
    arrowFunc4((x:number) => {let c = 0;return 1});
    // failed
    arrowFunc2((x:number, y:number, z:number) => {let c = 0;return 1});
    arrowFunc2(str);
    arrowFunc3((x:number, y:number, z:number) => {let c = 0;return 1});
    arrowFunc3(str);
    arrowFunc4((x:number, y:number, z:number) => {let c = 0;return 1});
    arrowFunc4(str);

    // test type inference
    // success
    funcArrowParam((x:number, y:number) => {let d = 0;return 1});
    funcArrowParam((x:number) => {let d = 0;return 1});
}

/* @@? 35:5 Error TypeError: No matching call signature for ((x: Double, y: Double, z: Double) => Int)  */
/* @@? 36:5 Error TypeError: No matching call signature for (String)  */
/* @@? 36:16 Error TypeError: Type 'String' is not compatible with type '(x: Double, y: Double) => Int' at index 1  */
/* @@? 52:5 Error TypeError: No matching call signature for ((x: Double, y: Double, z: Double) => Int)  */
/* @@? 53:5 Error TypeError: No matching call signature for (String)  */
/* @@? 53:16 Error TypeError: Type 'String' is not compatible with type 'Double|(x: Double, y: Double) => Int' at index 1  */
/* @@? 54:5 Error TypeError: No matching call signature for ((x: Double, y: Double, z: Double) => Int)  */
/* @@? 55:5 Error TypeError: No matching call signature for (String)  */
/* @@? 55:16 Error TypeError: Type 'String' is not compatible with type 'Double|Boolean|(x: Double, y: Double) => Int' at index 1  */
/* @@? 56:5 Error TypeError: No matching call signature for ((x: Double, y: Double, z: Double) => Int)  */
/* @@? 57:5 Error TypeError: No matching call signature for (String)  */
/* @@? 57:16 Error TypeError: Type 'String' is not compatible with type 'Double|Boolean|(x: Double, y: Double) => Int' at index 1  */
