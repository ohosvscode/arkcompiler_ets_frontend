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
@interface MyAnno {
    testProperty1: string
}

function foo(MyAnno({testProperty1: ""}) x: int) {
}

function foo(MyAnno({testProperty1: ""}) x: int, MyAnno({testProperty1: ""}) y: string) {
}

function foo(MyAnno({testProperty1: ""}) x: int, MyAnno({testProperty1: ""}) y: string) {
}

/* @@? 20:10 Error TypeError: Only abstract or native methods can't have body. */
/* @@? 20:14 Error TypeError: The type of parameter 'MyAnno' cannot be inferred */
/* @@? 20:20 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 20:20 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 20:20 Error TypeError: need to specify target type for class composite */
/* @@? 20:42 Error SyntaxError: Unexpected token 'x'. */
/* @@? 20:45 Error SyntaxError: Unexpected token 'int'. */
/* @@? 20:45 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 20:48 Error SyntaxError: Unexpected token ')'. */
/* @@? 20:50 Error SyntaxError: Unexpected token '{'. */
/* @@? 23:1 Error TypeError: Function foo is already declared. */
/* @@? 23:14 Error TypeError: The type of parameter 'MyAnno' cannot be inferred */
/* @@? 23:20 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 23:20 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 23:20 Error TypeError: need to specify target type for class composite */
/* @@? 23:42 Error SyntaxError: Unexpected token 'x'. */
/* @@? 23:45 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 23:45 Error SyntaxError: Unexpected token 'int'. */
/* @@? 23:48 Error SyntaxError: Unexpected token ','. */
/* @@? 23:50 Error SyntaxError: Unexpected token 'MyAnno'. */
/* @@? 23:50 Error TypeError: This expression is not callable. */
/* @@? 23:50 Error TypeError: Annotation missing '@' symbol before annotation name. */
/* @@? 23:78 Error SyntaxError: Unexpected token 'y'. */
/* @@? 23:81 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 23:81 Error TypeError: Type name 'string' used in the wrong context */
/* @@? 23:87 Error SyntaxError: Unexpected token ')'. */
/* @@? 23:89 Error SyntaxError: Unexpected token '{'. */
/* @@? 26:1 Error TypeError: Function foo is already declared. */
/* @@? 26:14 Error TypeError: The type of parameter 'MyAnno' cannot be inferred */
/* @@? 26:20 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 26:20 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 26:20 Error TypeError: need to specify target type for class composite */
/* @@? 26:42 Error SyntaxError: Unexpected token 'x'. */
/* @@? 26:45 Error SyntaxError: Unexpected token 'int'. */
/* @@? 26:45 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 26:48 Error SyntaxError: Unexpected token ','. */
/* @@? 26:50 Error SyntaxError: Unexpected token 'MyAnno'. */
/* @@? 26:50 Error TypeError: Annotation missing '@' symbol before annotation name. */
/* @@? 26:50 Error TypeError: This expression is not callable. */
/* @@? 26:78 Error SyntaxError: Unexpected token 'y'. */
/* @@? 26:81 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 26:81 Error TypeError: Type name 'string' used in the wrong context */
/* @@? 26:87 Error SyntaxError: Unexpected token ')'. */
/* @@? 26:89 Error SyntaxError: Unexpected token '{'. */
