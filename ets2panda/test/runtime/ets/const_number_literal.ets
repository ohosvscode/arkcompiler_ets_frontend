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

function main(): void {
    // test hex
    const x1 : number = 0xffff0000
    arktest.assertEQ(x1, 4294901760)
    const x2 : number = 0xf0000000
    arktest.assertEQ(x2, 4026531840)
    const x3 : number = 0xff00
    arktest.assertEQ(x3, 65280)
    const x4 : number = 0xffffffffff000000
    arktest.assertEQ(x4, 18446744073692774400)
    const x5 : number = 18446744073692774400
    arktest.assertEQ(x5, 18446744073692774400)

    // test bin
    const y1 : number = 0b11111111111111110000000000000000
    arktest.assertEQ(y1, 4294901760)
    const y2 : number = 0b11110000000000000000000000000000
    arktest.assertEQ(y2, 4026531840)
    const y3 : number = 0b1111111100000000
    arktest.assertEQ(y3, 65280)
    const y4 : number = 0b1111111111111111111111111111111111111111000000000000000000000000
    arktest.assertEQ(y4, 18446744073692774400)

    // test oct
    const z1 : number = 0o37777600000
    arktest.assertEQ(z1, 4294901760)
    const z2 : number = 0o36000000000
    arktest.assertEQ(z2, 4026531840)
    const z3 : number = 0o177400
    arktest.assertEQ(z3, 65280)
    const z4 : number = 0o1777777777777700000000
    arktest.assertEQ(z4, 18446744073692774400)
}
