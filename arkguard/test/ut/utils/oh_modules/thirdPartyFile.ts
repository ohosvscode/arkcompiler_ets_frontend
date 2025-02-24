/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

export * as ExportModule from './exportFile1';
export default function ExportFunction(): void {}
export class HttpClient {}
let exportVar = 1;
export { exportVar };
export { default as ModuleNs } from './exportFile1';
export var exportVar2 = 1;
export var {
  a,
  e: [c],
  b,
} = { a: 1, e: [1], b: 3 }; // a, c, b will not be collected into export whiteList yet
export default function* foo() {}
namespace ns {
  export function foo1() {}
}
