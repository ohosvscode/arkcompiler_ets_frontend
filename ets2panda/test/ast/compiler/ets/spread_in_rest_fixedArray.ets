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

function foo(a: int, b:number, ...args: FixedArray<int>) {
    console.log(args.length);
}

function main() {
    let a : FixedArray<int> = [1,2];
    /* @@ label */foo(3, /* @@ label1 */...[1,2], 4, 5);
}

/* @@@ label Error TypeError: No matching call signature for foo(Int, Int, Int, Int)  */
/* @@@ label1 Error TypeError: Spread argument cannot be passed for ordinary parameter.  */
