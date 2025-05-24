"use static"
/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

for await (/* @@ label1 */;/* @@ label2 */;i < count/* @@ label3 */; ++i/* @@ label */) {
    result = result + p[i]!.awaitResolution() * a[i];
}
for (let i? : Number = 1;;)  { break; }

/* @@@ label1 Error SyntaxError: Unexpected token ';'. */
/* @@@ label2 Error SyntaxError: Unexpected token ';'. */
/* @@? 17:44 Error TypeError: Unresolved reference i */
/* @@? 17:44 Error TypeError: Bad operand type, the types of the operands must be numeric, same enumeration, or boolean type. */
/* @@? 17:48 Error TypeError: Function name 'count' used in the wrong context */
/* @@@ label3 Error SyntaxError: Expected ')', got ';'. */
/* @@@ label Error SyntaxError: Unexpected token ')'. */
/* @@? 17:89 Error SyntaxError: Unexpected token '{'. */
/* @@? 18:5 Error TypeError: Unresolved reference result */
/* @@? 18:23 Error TypeError: Unresolved reference p */
/* @@? 18:23 Error TypeError: Indexed access is not supported for such expression type. */
/* @@? 18:49 Error TypeError: Unresolved reference a */
/* @@? 18:49 Error TypeError: Indexed access is not supported for such expression type. */
