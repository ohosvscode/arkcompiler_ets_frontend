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

let a : Number[]|[Number, Number]|[Int, Int]|null
let b : Int[]|[Number, Number]|string[]|null
let c : Number[]|Byte[]|null

function main() {
    a = [1, 2]
    b = [1.0, 2.0]
    c = [1, 2]
}

/* @@? 21:9 Error TypeError: Type 'Array<Int>' cannot be assigned to type 'Array<Double>|[Double, Double]|[Int, Int]|null' */
/* @@? 22:9 Error TypeError: Type 'Array<Double>' cannot be assigned to type 'Array<Int>|[Double, Double]|Array<String>|null' */
/* @@? 23:9 Error TypeError: Type 'Array<Int>' cannot be assigned to type 'Array<Double>|Array<Byte>|null' */
