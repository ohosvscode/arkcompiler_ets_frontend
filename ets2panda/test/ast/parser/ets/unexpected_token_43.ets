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

let v2 = `--- ${y + abc ${y} = ${ n*2 }!`/* @@ label1 */} ---`;`

/* @@? 16:17 Error TypeError: Unresolved reference y */
/* @@? 16:21 Error TypeError: Unresolved reference abc */
/* @@? 16:25 Error SyntaxError: Expected '}', got 'identification literal'. */
/* @@? 16:35 Error TypeError: Unresolved reference n */
/* @@? 16:35 Error TypeError: Bad operand type, the types of the operands must be numeric type. */
/* @@? 16:35 Error TypeError: Bad operand type, the types of the operands must be numeric type. */
/* @@? 16:57 Error SyntaxError: Unexpected token '}'. */
/* @@? 16:62 Error TypeError: Bad operand type, the type of the operand must be numeric type. */
/* @@? 26:79 Error SyntaxError: Invalid left-hand side in prefix operation. */