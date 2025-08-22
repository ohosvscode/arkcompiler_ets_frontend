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

let a = new String("🚀world🌏")
let array: FixedArray<char>  = [c'🚀', c'w', c'o', c'r', c'l', c'd', c'🌏']
let stringFromArray = new String(array)
arktest.assertEQ(a, stringFromArray)
for(let i = 0; i < a.length; i++) {
    arktest.assertEQ(a[i], stringFromArray[i])
}
let charArrayFromString = a.getChars()
for(let i = 0; i < charArrayFromString.length; i++) {
    arktest.assertEQ(charArrayFromString[i], array[i])
}
arktest.assertEQ(c'\u{1F680}', c'🚀')
arktest.assertEQ(128640 as char, c'🚀')