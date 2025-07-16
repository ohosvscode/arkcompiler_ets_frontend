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

async a => ...delete const { p } = [];

/* @@? 16:7 Error SyntaxError: 'async' flags must be used for functions only at top-level.  */
/* @@? 16:9 Error SyntaxError: Unexpected token, expected an identifier.  */
/* @@? 16:9 Error SyntaxError: Unexpected token, expected '('.  */
/* @@? 16:12 Error SyntaxError: Rest parameter should be either array or tuple type.  */
/* @@? 16:12 Error TypeError: The type of parameter 'delete' cannot be inferred  */
/* @@? 16:22 Error SyntaxError: Parameter declaration should have an explicit type annotation.  */
/* @@? 16:22 Error SyntaxError: Rest parameter must be the last formal parameter.  */
/* @@? 16:30 Error TypeError: Unresolved reference p  */
/* @@? 16:34 Error SyntaxError: Unexpected token '='.  */
/* @@? 16:34 Error TypeError: Indexed access is not supported for such expression type.  */
/* @@? 16:37 Error SyntaxError: Unexpected token ']'.  */
/* @@? 16:38 Error SyntaxError: Unexpected token, expected ']'.  */
