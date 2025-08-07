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

function callback(a1: string, a2?: string) {
  console.info(a1);
  console.info(a2);
}

setTimeout(callback, 1, "arg1"); //error

setInterval(callback, 1, "arg1"); //error

taskpool.execute(callback, "arg1"); //error

let task = new Task(callback, "arg1"); //error

let task2 = new Task("job", callback, "arg1"); //error

group.addTask(callback, "arg1"); //error

EAWorker.run(callback, "arg1"); //error


setTimeout(callback, 1, "arg1", ""); //valid

setInterval(callback, 1, "arg1", undefined); //valid

taskpool.execute(callback, "arg1", null); //valid

let group = new TaskGroup(); //valid

let task3 = new Task(callback, "arg1", undefined); //valid

let task4 = new Task("job", callback, "arg1", ""); //valid

group.addTask(callback, "arg1", ""); //valid

EAWorker.run(callback, "arg1", undefined); //valid
