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

interface A {
	<property>name:string
}
let a : A = {name:"name"}

/* @@? 24:9 Error TypeError: Cannot use type 'void' as value.  */
/* @@? 17:2 Error SyntaxError: Unexpected token, expected 'private' or identifier.  */
/* @@? 17:11 Error SyntaxError: Interface fields must have type annotation.  */
/* @@? 17:12 Error TypeError: Cannot find type 'name'.  */
/* @@? 17:12 Error TypeError: Cannot find type 'name'.  */
/* @@? 17:16 Error SyntaxError: Unexpected token, expected ','.  */
/* @@? 17:16 Error SyntaxError: Unexpected token, expected 'private' or identifier.  */
/* @@? 18:1 Error SyntaxError: Interface fields must have type annotation.  */
/* @@? 19:1 Error SyntaxError: Invalid Type.  */
/* @@? 19:5 Error TypeError: Cannot find type 'a'.  */
/* @@? 19:5 Error TypeError: Cannot find type 'a'.  */
/* @@? 19:7 Error SyntaxError: Unexpected token, expected ','.  */
/* @@? 19:7 Error SyntaxError: Unexpected token, expected 'private' or identifier.  */
/* @@? 19:11 Error SyntaxError: Interface fields must have type annotation.  */
/* @@? 19:13 Error SyntaxError: Invalid Type.  */
/* @@? 19:13 Error SyntaxError: Unexpected token, expected ','.  */
/* @@? 19:13 Error SyntaxError: Unexpected token, expected 'private' or identifier.  */

