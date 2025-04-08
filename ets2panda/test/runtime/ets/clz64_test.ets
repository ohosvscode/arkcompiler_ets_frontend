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
    let result = clz64(0x00000000FFFFFFFF);
    assertEQ(result, 32);

    let result1 = clz64(0xFFFFFFFFFFFFFFFF);
    assertEQ(result1, 0);

    let result2 = clz64(0x0);
    assertEQ(result2, 64);

    let result3 = clz64(0o37777777777);
    assertEQ(result3, 32);

    let result4 = clz64(0o177777);
    assertEQ(result4, 48);

    let result5 = clz64(0o1777777777777777777777);
    assertEQ(result5, 0);

    let result6 = clz64(0b0000000000000000000000000000000011111111111111111111111111111111);
    assertEQ(result6, 32);

    let tmp: int = -1;
    assertEQ(clz64(tmp), 32);

    let tmp1 = 0x00000000FFFFFFFF;
    assertEQ(clz64(tmp1), 32);

    let tmp2 = 0o37777777777;
    assertEQ(clz64(tmp2), 32);

    let tmp3 = 0b1111111111111111111111111111111111111111111111111111111111111111;
    assertEQ(clz64(tmp3), 0);

    let tmp4: byte = -1;
    assertEQ(clz64(tmp4), 56);

    let tmp5: byte = 12;
    assertEQ(clz64(tmp5), 60);

    let tmp6: char = '0';
    assertEQ(clz64(tmp6), 58);

    let tmp7:short = 32767;
    assertEQ(clz64(tmp7), 49);

    let tmp8:short = -1;
    assertEQ(clz64(tmp8), 48);
}