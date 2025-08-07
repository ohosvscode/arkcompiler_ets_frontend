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
  a, b, c
}

enum INT_ENUM_2 {
  b, c, d, e
}

enum STR_ENUM_1 {
    a = "a", b = "b"
}

enum STR_ENUM_2 {
    b = "d", c = "e"
}

function int_enum_conversions(int_enum_1: INT_ENUM_1, int_enum_2: INT_ENUM_2, i: int, l: long, s: short, n: number,
                                d: double)
{
    // -----------------------------------------------------------------------------------------------------------------
    // CTE:
    // -----------------------------------------------------------------------------------------------------------------
    i = int_enum_1 as int
    l = int_enum_1 as long
    s = int_enum_1 as short
    n = int_enum_1 as number
    d = int_enum_1 as double

    int_enum_1 = i as INT_ENUM_1
    int_enum_1 = l as INT_ENUM_1
    int_enum_1 = s as INT_ENUM_1
    int_enum_1 = n as INT_ENUM_1
    int_enum_1 = d as INT_ENUM_1

    int_enum_2 = int_enum_1
    int_enum_2 = int_enum_1 as INT_ENUM_2

    // Narrowing:
    int_enum_1 = i
    int_enum_1 = l
    int_enum_1 = s
    int_enum_1 = 1
    s = int_enum_1 // CTE!!!

    // Incompatible types:
    int_enum_1 = n
    int_enum_1 = d
    int_enum_1 = 1.0
    int_enum_1 = "a"
    int_enum_1 = INT_ENUM_1.fromValue(l)
    int_enum_1 = INT_ENUM_1.fromValue(1.0)
    int_enum_1 = INT_ENUM_1.fromValue("a")
    int_enum_1 = INT_ENUM_1.fromValue(n)
    int_enum_1 = INT_ENUM_1.fromValue(d)
    // -----------------------------------------------------------------------------------------------------------------
    // OK:
    // -----------------------------------------------------------------------------------------------------------------
    // RTE, if value is not equal to one of enum constants, otherwise OK:
    int_enum_1 = int_enum_1
    int_enum_1 = INT_ENUM_1.fromValue(i)
    int_enum_1 = INT_ENUM_1.fromValue(s)    // Implicit widening
    int_enum_1 = INT_ENUM_1.fromValue(Short.toInt(s))
    int_enum_1 = INT_ENUM_1.fromValue(Long.toInt(l))
    int_enum_1 = INT_ENUM_1.fromValue(Double.toInt(n))
    int_enum_1 = INT_ENUM_1.fromValue(Double.toInt(d))
    int_enum_1 = INT_ENUM_1.fromValue(1)
    int_enum_1 = INT_ENUM_1.fromValue(10)
    int_enum_1 = INT_ENUM_1.fromValue(Double.toInt(1.0))
    int_enum_1 = INT_ENUM_1.fromValue(int_enum_2)

    // Widening:
    i = int_enum_1
    l = int_enum_1
    n = int_enum_1
    d = int_enum_1
    // -----------------------------------------------------------------------------------------------------------------
}

function str_enum_conversions(str_enum_1: STR_ENUM_1, str_enum_2: STR_ENUM_2, s: string) {
    // -----------------------------------------------------------------------------------------------------------------
    // CTE:
    // -----------------------------------------------------------------------------------------------------------------
    s = str_enum_1 as string
    str_enum_1 = s as STR_ENUM_1

    str_enum_2 = str_enum_1
    str_enum_2 = str_enum_1 as STR_ENUM_2

    // Narrowing:
    str_enum_1 = s
    str_enum_1 = "a"

    // Incompatible types:
    str_enum_1 = 1
    str_enum_1 = 1.0
    str_enum_1 = STR_ENUM_1.fromValue(1)
    str_enum_1 = STR_ENUM_1.fromValue(1.0)
    // -----------------------------------------------------------------------------------------------------------------
    // OK:
    // -----------------------------------------------------------------------------------------------------------------
    // RTE, if value is not equal to one of enum constants, otherwise OK:
    str_enum_1 = str_enum_1
    str_enum_1 = STR_ENUM_1.fromValue(s)
    str_enum_1 = STR_ENUM_1.fromValue("a")
    str_enum_1 = STR_ENUM_1.fromValue("x")
    str_enum_1 = STR_ENUM_1.fromValue(str_enum_2)

    // Widening:
    s = str_enum_1
    // -----------------------------------------------------------------------------------------------------------------
}

/* @@? 38:9 Error TypeError: Cannot cast type 'INT_ENUM_1' to 'Int' */
/* @@? 39:9 Error TypeError: Cannot cast type 'INT_ENUM_1' to 'Long' */
/* @@? 40:9 Error TypeError: Cannot cast type 'INT_ENUM_1' to 'Short' */
/* @@? 41:9 Error TypeError: Cannot cast type 'INT_ENUM_1' to 'Double' */
/* @@? 42:9 Error TypeError: Cannot cast type 'INT_ENUM_1' to 'Double' */

/* @@? 44:18 Error TypeError: Cannot cast type 'Int' to 'INT_ENUM_1' */
/* @@? 45:18 Error TypeError: Cannot cast type 'Long' to 'INT_ENUM_1' */
/* @@? 46:18 Error TypeError: Cannot cast type 'Short' to 'INT_ENUM_1' */
/* @@? 47:18 Error TypeError: Cannot cast type 'Double' to 'INT_ENUM_1' */
/* @@? 48:18 Error TypeError: Cannot cast type 'Double' to 'INT_ENUM_1' */

/* @@? 50:18 Error TypeError: Type 'INT_ENUM_1' cannot be assigned to type 'INT_ENUM_2' */
/* @@? 51:18 Error TypeError: Cannot cast type 'INT_ENUM_1' to 'INT_ENUM_2' */

/* @@? 54:18 Error TypeError: Type 'Int' cannot be assigned to type 'INT_ENUM_1' */
/* @@? 55:18 Error TypeError: Type 'Long' cannot be assigned to type 'INT_ENUM_1' */
/* @@? 56:18 Error TypeError: Type 'Short' cannot be assigned to type 'INT_ENUM_1' */
/* @@? 57:18 Error TypeError: Type 'Int' cannot be assigned to type 'INT_ENUM_1' */

// TypeError expected for line 58, but did not reported. See #27649 for more info.

/* @@? 61:18 Error TypeError: Type 'Double' cannot be assigned to type 'INT_ENUM_1' */
/* @@? 62:18 Error TypeError: Type 'Double' cannot be assigned to type 'INT_ENUM_1' */
/* @@? 63:18 Error TypeError: Type 'Double' cannot be assigned to type 'INT_ENUM_1' */
/* @@? 64:18 Error TypeError: Type '"a"' cannot be assigned to type 'INT_ENUM_1' */
/* @@? 65:18 Error TypeError: No matching call signature for fromValue(Long) */
/* @@? 65:39 Error TypeError: Type 'Long' is not compatible with type 'Int' at index 1 */
/* @@? 66:18 Error TypeError: No matching call signature for fromValue(Double) */
/* @@? 66:39 Error TypeError: Type 'Double' is not compatible with type 'Int' at index 1 */
/* @@? 67:18 Error TypeError: No matching call signature for fromValue("a") */
/* @@? 67:39 Error TypeError: Type '"a"' is not compatible with type 'Int' at index 1 */
/* @@? 68:18 Error TypeError: No matching call signature for fromValue(Double) */
/* @@? 68:39 Error TypeError: Type 'Double' is not compatible with type 'Int' at index 1 */
/* @@? 69:18 Error TypeError: No matching call signature for fromValue(Double) */
/* @@? 69:39 Error TypeError: Type 'Double' is not compatible with type 'Int' at index 1 */

/* @@? 98:9 Error TypeError: Cannot cast type 'STR_ENUM_1' to 'String' */
/* @@? 99:18 Error TypeError: Cannot cast type 'String' to 'STR_ENUM_1' */

/* @@? 101:18 Error TypeError: Type 'STR_ENUM_1' cannot be assigned to type 'STR_ENUM_2' */
/* @@? 102:18 Error TypeError: Cannot cast type 'STR_ENUM_1' to 'STR_ENUM_2' */

/* @@? 105:18 Error TypeError: Type 'String' cannot be assigned to type 'STR_ENUM_1' */
/* @@? 106:18 Error TypeError: Type '"a"' cannot be assigned to type 'STR_ENUM_1' */

/* @@? 109:18 Error TypeError: Type 'Int' cannot be assigned to type 'STR_ENUM_1' */
/* @@? 110:18 Error TypeError: Type 'Double' cannot be assigned to type 'STR_ENUM_1' */
/* @@? 111:18 Error TypeError: No matching call signature for fromValue(Int) */
/* @@? 111:39 Error TypeError: Type 'Int' is not compatible with type 'String' at index 1 */
/* @@? 112:18 Error TypeError: No matching call signature for fromValue(Double) */
/* @@? 112:39 Error TypeError: Type 'Double' is not compatible with type 'String' at index 1 */
