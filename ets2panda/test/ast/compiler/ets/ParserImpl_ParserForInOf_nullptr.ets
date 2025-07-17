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

{% for 
  const enum Direction {
   __empty = 1,
  }

 in instance.CONST, 'Value: 56'
entifiers %}
{% for item in default_value %}
/*---
desc: Interface fields with specified types
tags: [compile-only, negative]
params: "{{id}}: {{item.type}} = {{item.value}}"
---*/

interface Name {
  {{ return "sfn_base"; 
}}: {{item.type}} = {{item.value}}
}

{% endfor %}
{% endfor %}

/* @@? 16:2 Error SyntaxError: Unexpected token '%'. */
/* @@? 16:4 Error SyntaxError: Unexpected token 'for'. */
/* @@? 17:3 Error SyntaxError: Expected '(', got 'const'. */
/* @@? 21:2 Error SyntaxError: Invalid left-hand side in 'for' statement: must have a single binding. */
/* @@? 21:2 Error SyntaxError: Expected ')', got 'identification literal'. */
/* @@? 21:2 Error TypeError: Unresolved reference in */
/* @@? 21:5 Error SyntaxError: Unexpected token 'instance'. */
/* @@? 21:5 Error TypeError: Unresolved reference instance */
/* @@? 21:19 Error SyntaxError: Unexpected token ','. */
/* @@? 21:21 Error SyntaxError: Unexpected token 'Value: 56'. */
/* @@? 22:1 Error TypeError: Unresolved reference entifiers */
/* @@? 22:12 Error SyntaxError: Unexpected token '}'. */
/* @@? 23:2 Error SyntaxError: Unexpected token '%'. */
/* @@? 23:4 Error SyntaxError: Unexpected token 'for'. */
/* @@? 23:8 Error SyntaxError: Expected '(', got 'identification literal'. */
/* @@? 23:16 Error TypeError: Unresolved reference default_value */
/* @@? 23:16 Error TypeError: 'For-of' statement source expression is not of iterable type. */
/* @@? 23:31 Error SyntaxError: Unexpected token '}'. */
/* @@? 30:1 Error SyntaxError: Expected ')', got 'interface'. */
/* @@? 31:3 Error SyntaxError: Unexpected token, expected 'private' or identifier. */
/* @@? 31:4 Error SyntaxError: Unexpected token, expected ','. */
/* @@? 31:4 Error SyntaxError: Unexpected token, expected 'private' or identifier. */
/* @@? 31:4 Error SyntaxError: Identifier expected. */
/* @@? 31:6 Error SyntaxError: Unexpected token, expected 'private' or identifier. */
/* @@? 31:6 Error SyntaxError: Unexpected token, expected ','. */
/* @@? 31:6 Error SyntaxError: Identifier expected. */
/* @@? 31:13 Error SyntaxError: Identifier expected. */
/* @@? 31:13 Error SyntaxError: Unexpected token, expected ','. */
/* @@? 31:13 Error SyntaxError: Unexpected token, expected 'private' or identifier. */
/* @@? 31:23 Error SyntaxError: Identifier expected. */
/* @@? 32:3 Error SyntaxError: Unexpected token ':'. */
/* @@? 32:5 Error SyntaxError: Unexpected token '{'. */
/* @@? 32:7 Error TypeError: Unresolved reference item */
/* @@? 32:19 Error SyntaxError: Unexpected token '='. */
/* @@? 32:21 Error SyntaxError: Unexpected token '{'. */
/* @@? 35:2 Error SyntaxError: Unexpected token '%'. */
/* @@? 35:4 Error SyntaxError: Unexpected token 'endfor'. */
/* @@? 35:4 Error TypeError: Unresolved reference endfor */
/* @@? 35:12 Error SyntaxError: Unexpected token '}'. */
/* @@? 36:2 Error SyntaxError: Unexpected token '%'. */
/* @@? 36:4 Error SyntaxError: Unexpected token 'endfor'. */
/* @@? 36:12 Error SyntaxError: Unexpected token '}'. */
/* @@? 81:1 Error SyntaxError: Expected '}', got 'end of stream'. */
