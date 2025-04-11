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

let err1: AggregateError = new AggregateError([1, 2]) // NOT OK
let err2: AggregateError = new AggregateError(['a', 'b']) // NOT OK

let errOk1: AggregateError = new AggregateError([new Error, new Error()]) // OK

let eArr = [new Error, new Error()]
let errOk2: AggregateError = new AggregateError(eArr) // OK

let eArr0 = [new Error, new Error()]
let eArrAlisa = eArr0
let errOk3: AggregateError = new AggregateError(eArrAlisa) // OK

// wait for union Error