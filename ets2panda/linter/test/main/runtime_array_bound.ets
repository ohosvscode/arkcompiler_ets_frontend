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
'use static'

const arr: int[] = [1, 2, 3, 4];

for (let i = 0; i < arr.length; i++) {
    arr[i]; //legal 不告警
}

for (let i = 0; i < 100; i++) {
    console.log(i); //legal 不告警
}

const arr2: int[] = [1, 2, 3, 4];
for (let i = 0; i < 100; i++) {
    arr2[10] //should report  不告警
}

const arr3: int[] = [1, 2, 3, 4];
for (let i = 0; i < arr3.length; i++) {
    arr3[10] //should report 不告警
}

const arr4: int[] = [1, 2, 3, 4];
let x: int = 3;
for (let i = 0; i < arr4.length; i++) {
    arr4[x]; //should report 不告警
}

const arr5: int[] = [1, 2, 3, 4];
for (let i = 0; i < 10; i++) {
    arr5[i]; //should report 不告警
}


const arr6: int[] = [1, 2, 3, 4];
if (arr6.length > 10) {
    arr6[10] //不告警
}

const arr7: int[] = [1, 2, 3, 4];
if (arr7.length > 10) {
    return; //不告警
}

arr7[10]

const arr8: int[] = [1, 2, 3, 4];
const index: int = 9;
if (arr8.length > 10 && index > 0) {
    return;
}

arr8[index];  //不告警

const arr9: int[] = [1, 2, 3, 4];
if (arr9.length > 10 && index > 0) {
    arr9[index]; //不告警
}

const arr10: int[] = [1, 2, 3, 4];
if (index > 0) {
    arr10[index]; //告警
}

const arr10: int[] = [1, 2, 3, 4];
let newIndex = 10;
if (arr10.length > newIndex) {
    return;
}

newIndex = 22;

arr10[newIndex]; //告警

//Case 1
let arr1 = [1, 2, 3, 4, 5]

if(arr1.length > 10) {
arr1[10]; //不告警
}
//Case 2
for(let i = 0; i < arr1.length; i++) {
arr1[i]; //不告警
}

//Case3
function foo(index:int) {
let arr1 = [1, 2, 3, 4, 5];
if(index < arr1.length) {
arr1[index]; //不告警
}
}

//Case4
function foo(index:int) {
let arr1 = [1, 2, 3, 4, 5];
if(index > arr1.length) {
return;
}
arr1[index]; //不告警
}

//Case5
function foo(index:int) {
let arr1 = [1, 2, 3, 4, 5];
if(index > arr1.length) {
return;
}
index = 10;
arr1[index]; //告警
}

// case6 表达式
let arr1:number[] = [1, 1.5,45,2]

function foo(i:number):number{
return i;
}

arr1[3*5] = 23; // 漏报
arr1[parseInt("16")] = 23; // 漏报
arr1[foo(16)] = 23 // 漏报

// case7 下标是特殊数字
let arr1:number[] = [1, 1.5,45,2]

arr1[Number.MAX_VALUE] = 23; // 漏报
arr1[Number.MAX_SAFE_INTEGER] = 23; // 漏报

// case8 下标是有括号，有+号，是枚举值
// 联合类型
let arr1:number[] = [1, 1.5,45,2]

function foo(i:number):number{
return i;
}

arr1[(24)] = 23; // 漏报
arr1[+24] = 23; // 漏报
enum TE{
AA = 12
}
arr1[TE.AA] = 12; // 漏报


