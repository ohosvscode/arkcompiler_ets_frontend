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

"use shared"
export function sharedFunction() {}

function concurrentFunc() {
    "use concurrent"
}

function normal() {}

normal('use concurrent');

const variable = 'use concurrent';

switch (variable) {
    case 'use concurrent:
        break;
}

normal('use shared');

const variable2 = 'use shared';

switch (variable2) {
    case 'use shared':
        break;
}

function fun11(){
  "use concurrent"
}

async function fun12(){
  "use concurrent"
  return 10
}

const fun14 = (par:number):[number| string,boolean]=>{
  "use concurrent"
  return [10, true];
}

let fun15 = () => {
  "use concurrent"
};

function createMa1p<K, V>(keys: K[], values: V[]): Map<K, V> {
  "use concurrent"
  const map = new Map<K, V>();
  keys.forEach((key, index) => {
    map.set(key, values[index]);
  });
  return map;
}

function fun16(){
  "use concurrent"
}

function fun10(){
  ()=>{
    "use concurrent"
  }
}
const fun17 = (par:number):[number| string,boolean]=>{
  ()=>{
    "use concurrent"
  }
  return [10, true];
}

let fun18 = () => {
  ()=>{
    "use concurrent"
  }
};

{
  ()=>{
    "use concurrent"
  }
}

namespace Sendable1{
  function fun16(){
    "use concurrent"
  }
}
let c1 = "use concurrent"
let c2 = 'use concurrent'
let c3 = use concurrent

let e = "use concurrent";
function foo11(e:string) {
  switch (e){
    case "":
      console.log('E.RED');
      break;
    case "use concurrent":
      console.log('use concurrent');
      break;
  }
}

let poem = use concurrent 'use concurrent' "use concurrent" use concurrent;
console.log(poem);

class test1 {
  str1 = "use concurrent"
 constructor() {
   "use concurrent"
 }
  func1() {
    "use concurrent"
    return "use concurrent"
  }
  static{
    "use concurrent"
    console.log('use concurrent');
  }

static func2(pa: string) {
    "use concurrent"
    console.log('use concurrent');
    return "use concurrent"
  }
}
test1.func2("use concurrent")