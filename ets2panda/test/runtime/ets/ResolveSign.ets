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

function main() {

    let a = (-1)
    let b = -(1)
    let c = -(-(1))
    let d = -(-1)
    let e = -(-(-(-1)))
    let f = -(-a)
    let g = -(-(-a))
    let h = -(e)
    let i = - - -1

    assertEQ(a, -1)
    assertEQ(b, -1)
    assertEQ(c, 1)
    assertEQ(d, 1)
    assertEQ(e, 1)
    assertEQ(f, -1)
    assertEQ(g, 1)
    assertEQ(h, -1)
    assertEQ(i, -1)

}