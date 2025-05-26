"use static"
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

class A {
	func1(list : number, final : number) {
		while(true) {
			if(false) {
				break;
			} else {
				let endSequence = false
				this.func(list, final, endSequence)
			}
		}
	}
}

/* @@? 18:7 Error TypeError: Only abstract or native methods can't have body. */
/* @@? 18:23 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 18:23 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 18:23 Error SyntaxError: Unexpected token, expected an identifier. */
/* @@? 18:29 Error SyntaxError: Unexpected token ':'. */
/* @@? 18:31 Error SyntaxError: number is a predefined type, cannot be used as an identifier */
/* @@? 18:37 Error SyntaxError: Unexpected token ')'. */
/* @@? 18:37 Error SyntaxError: Field type annotation expected. */
/* @@? 18:39 Error SyntaxError: Unexpected token '{'. */
/* @@? 19:3 Error SyntaxError: Unexpected token 'while'. */
/* @@? 19:8 Error SyntaxError: Unexpected token '('. */
/* @@? 19:9 Error SyntaxError: Unexpected token 'true'. */
/* @@? 19:13 Error SyntaxError: Unexpected token ')'. */
/* @@? 19:15 Error SyntaxError: Unexpected token '{'. */
/* @@? 20:4 Error SyntaxError: Unexpected token 'if'. */
/* @@? 20:6 Error SyntaxError: Unexpected token '('. */
/* @@? 20:7 Error SyntaxError: Unexpected token 'false'. */
/* @@? 20:12 Error SyntaxError: Unexpected token ')'. */
/* @@? 20:14 Error SyntaxError: Unexpected token '{'. */
/* @@? 21:5 Error SyntaxError: Unexpected token 'break'. */
/* @@? 22:6 Error SyntaxError: Unexpected token 'else'. */
/* @@? 22:11 Error SyntaxError: Unexpected token '{'. */
/* @@? 24:5 Error TypeError: Cannot reference 'this' in this context. */
/* @@? 24:10 Error TypeError: Property 'func' does not exist on type 'Error' */
/* @@? 24:21 Error SyntaxError: Unexpected token 'final'. */
/* @@? 26:3 Error SyntaxError: Unexpected token '}'. */
/* @@? 27:2 Error SyntaxError: Unexpected token '}'. */
/* @@? 28:1 Error SyntaxError: Unexpected token '}'. */
