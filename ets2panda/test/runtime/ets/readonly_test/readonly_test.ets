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

interface MetaDate {
    name:string;
    age?:number;
    readonly valueId?:number;
}

const meta:MetaDate = {name:"Bob", age: 25, valueId:2}

console.log(meta.name);
console.log(meta.age);
console.log(meta.valueId);

const date:MetaDate = {name:"Kelly"};
console.log(date.name);
console.log(date.age);
console.log(date.valueId);

