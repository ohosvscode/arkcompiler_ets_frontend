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

enum INT_ENUM_1 {
  a, b, c, d, e, f, g, h, k
}

enum INT_ENUM_2 {
  b, c, d, e
}

enum STR_ENUM_1 {
    a = "a", b = "b", c = "c"
}

enum STR_ENUM_2 {
    b = "b", c = "c"
}

function int_enum_conversions(int_enum_1: INT_ENUM_1, int_enum_2: INT_ENUM_2, i: int, l: long, s: short, n: number,
                                d: double)
{
    int_enum_1 = int_enum_1
    let new_enum_1 = int_enum_1 as INT_ENUM_1
    let new_enum_2: (INT_ENUM_1 | number) = int_enum_1 as INT_ENUM_1
    arktest.assertEQ(int_enum_1, INT_ENUM_1.a);

    int_enum_1 = INT_ENUM_1.fromValue(int_enum_2)
    arktest.assertEQ(int_enum_1, INT_ENUM_1.b);

    int_enum_1 = INT_ENUM_1.fromValue(i)
    arktest.assertEQ(int_enum_1, INT_ENUM_1.c);

    int_enum_1 = INT_ENUM_1.fromValue(Long.toInt(l))
    arktest.assertEQ(int_enum_1, INT_ENUM_1.d);

    int_enum_1 = INT_ENUM_1.fromValue(s)
    arktest.assertEQ(int_enum_1, INT_ENUM_1.e);

    int_enum_1 = INT_ENUM_1.fromValue(Double.toInt(n))
    arktest.assertEQ(int_enum_1, INT_ENUM_1.f);

    int_enum_1 = INT_ENUM_1.fromValue(Double.toInt(d))
    arktest.assertEQ(int_enum_1, INT_ENUM_1.g);

    int_enum_1 = INT_ENUM_1.fromValue(1)
    arktest.assertEQ(int_enum_1, INT_ENUM_1.b);

    int_enum_1 = INT_ENUM_1.fromValue(Double.toInt(0.0))
    arktest.assertEQ(int_enum_1, INT_ENUM_1.a);

    // Widening:
    i = int_enum_1
    arktest.assertEQ(i, 0);
    l = int_enum_1
    arktest.assertEQ(l, 0);
    n = int_enum_1
    arktest.assertEQ(n, 0);
    d = int_enum_1
    arktest.assertEQ(d, 0);
}

function str_enum_conversions(str_enum_1: STR_ENUM_1, str_enum_2: STR_ENUM_2, s: string) {
    str_enum_1 = str_enum_1
    let new_enum_1 = str_enum_1 as STR_ENUM_1
    let new_enum_2: (STR_ENUM_1 | number) = str_enum_1 as STR_ENUM_1
    arktest.assertEQ(str_enum_1, STR_ENUM_1.a);

    str_enum_1 = STR_ENUM_1.fromValue(str_enum_2)
    arktest.assertEQ(str_enum_1, STR_ENUM_1.b);

    str_enum_1 = STR_ENUM_1.fromValue(s)
    arktest.assertEQ(str_enum_1, STR_ENUM_1.c);

    str_enum_1 = STR_ENUM_1.fromValue("a")
    arktest.assertEQ(str_enum_1, STR_ENUM_1.a);

    // Widening:
    s = str_enum_1
    arktest.assertEQ(s, "a");
}

function main(): void {
    int_enum_conversions(INT_ENUM_1.a, INT_ENUM_2.c, 2, 3, 4, 5.0, 6.0)
    str_enum_conversions(STR_ENUM_1.a, STR_ENUM_2.b, "c")
}
