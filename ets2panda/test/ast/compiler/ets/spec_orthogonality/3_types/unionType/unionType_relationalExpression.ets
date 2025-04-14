/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * CHAPTER 3.20
 * unionType:
 *     type ('|' type)*
 *     ;
 *
 * CHAPTER 7.24
 * relationalExpression: 
 *     expression '<' expression
 *     | expression '>' expression
 *     | expression '<=' expression
 *     | expression '>=' expression
 *     ;
 */

type FuncTypeWithOptionalParameters = (x: boolean | number) => Promise<void>

let foo: FuncTypeWithOptionalParameters = (x: boolean | number): Promise<void> => {};
foo = (x: boolean | number): Promise<void> => {};
await foo(5 < 10);
