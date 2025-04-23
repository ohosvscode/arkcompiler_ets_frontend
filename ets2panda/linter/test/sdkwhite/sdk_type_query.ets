/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

import * as work from '@kit.ArkTS';
import { worker } from '@kit.ArkTS';
import { worker as w } from '@kit.ArkTS';




const parentPort = worker.parentPort;
const workerPort = worker.workerPort;
const workerA = {
    parentPort: worker.parentPort
}
const workerB = work.worker;
const parentPortA = w.parentPort;
const workerport = worker.workerPort;

parentPort.self; // Error

workerPort.self; // Error

workerA.parentPort.self; // Error

workerB.parentPort.self; // Error

w.parentPort.self; // Error

worker.parentPort.self; // Error

work.worker.parentPort.self; // error

interface SelfName {
    name: string;
}
interface ParentPort {
    self: SelfName;
}
interface WorkerPort {
    self: SelfName;
}

export const parentPortLoal:ParentPort = {
    self: {
        name: ''
    };
}
export const workerPortlocal:WorkerPort = {
    self: {
        name: ''
    };
}

console.log(parentPortLoal.self); 

console.log(workerPortlocal.self); 