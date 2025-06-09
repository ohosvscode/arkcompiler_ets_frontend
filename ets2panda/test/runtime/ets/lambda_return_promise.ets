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

const lam1 = async (): Promise<number> => { return 1 }
const lam2 = async (): Promise<number | string> => { return 2 }
const lam3 = async (): Promise<number | object> => { return 3 }
const lam4 = async (): Promise<Promise<number> | object> => { return 4 }

async function test() {
    let x1 = await lam1();
    assertEQ(x1,1)

    let x2 = await lam2();
    assertEQ(x2,2)

    let x3 = await lam3();
    assertEQ(x3,3)

    let x4 = await lam4();
    assertEQ(x4,4)
}

function main() {
    test()
}
