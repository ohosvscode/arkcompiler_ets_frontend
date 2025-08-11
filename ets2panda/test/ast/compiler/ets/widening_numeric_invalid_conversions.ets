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
  let shortVal: short = 30000;
  let shortToByte: byte = shortVal;

  let intVal: int = 2147483647;
  let intToByte: byte = intVal;
  let intToShort: short = intVal;

  let longVal: long = 9223372036854775807;
  let longToByte: byte = longVal;
  let longToShort: short = longVal;
  let longToInt: int = longVal;

  let floatVal: float = 3.14;
  let floatToByte: byte = floatVal;
  let floatToShort: short = floatVal;
  let floatToInt: int = floatVal;
  let floatToLong: long = floatVal;

  let doubleVal: double = 3.14;
  let doubleToByte: byte = doubleVal;
  let doubleToShort: short = doubleVal;
  let doubleToInt: int = doubleVal;
  let doubleToLong: long = doubleVal;
  let doubleToFloat: float = doubleVal;
}
/* @@? 18:27 TypeError: Type 'Short' cannot be assigned to type 'Byte'  */
/* @@? 21:25 TypeError: Type 'Int' cannot be assigned to type 'Byte'  */
/* @@? 22:27 TypeError: Type 'Int' cannot be assigned to type 'Short'  */
/* @@? 25:26 TypeError: Type 'Long' cannot be assigned to type 'Byte'  */
/* @@? 26:28 TypeError: Type 'Long' cannot be assigned to type 'Short'  */
/* @@? 27:24 TypeError: Type 'Long' cannot be assigned to type 'Int'  */
/* @@? 29:25 TypeError: Type 'Double' cannot be assigned to type 'Float'  */
/* @@? 29:25 TypeError: Floating-point value cannot be converted  */
/* @@? 30:27 TypeError: Type 'Float' cannot be assigned to type 'Byte'  */
/* @@? 31:29 TypeError: Type 'Float' cannot be assigned to type 'Short'  */
/* @@? 32:25 TypeError: Type 'Float' cannot be assigned to type 'Int'  */
/* @@? 33:27 TypeError: Type 'Float' cannot be assigned to type 'Long'  */
/* @@? 36:28 TypeError: Type 'Double' cannot be assigned to type 'Byte'  */
/* @@? 37:30 TypeError: Type 'Double' cannot be assigned to type 'Short'  */
/* @@? 38:26 TypeError: Type 'Double' cannot be assigned to type 'Int'  */
/* @@? 39:28 TypeError: Type 'Double' cannot be assigned to type 'Long'  */
/* @@? 40:30 TypeError: Type 'Double' cannot be assigned to type 'Float'  */
