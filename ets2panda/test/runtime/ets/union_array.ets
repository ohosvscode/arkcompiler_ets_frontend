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

class X {}
let a : Number[]|String[]|Boolean[]|null
let b : Int[]|String[]|Boolean[]|null
let c : String[]|char[]|Boolean[]|null
let d : Number[]|FixedArray<String>|X|()=>void|null|[Number, String]

function main() {
    a = [1, 2, 3]
    b = [1.0, 2.0, 3.0]
    c = ["1", "2", "3"]
    d = [1.0, 2.0]

    assertEQ((a as Number[])[0], 1)
    assertEQ((b as Int[])[0], 1)
    assertEQ((c as String[])[0], "1")
    assertEQ((d as Number[])[0], 1)
}
