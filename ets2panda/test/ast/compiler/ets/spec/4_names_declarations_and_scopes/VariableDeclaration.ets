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

/**
 * CHAPTER 4.7.1
 * variableDeclaration:
 *     identifier ('?')? ':' ('readonly')? type initializer?
 *     | identifier initializer
 *     ; 
 *
 * initializer:
 *     '=' expression
 *     ;
 */

let myVar: number;

let myVar0: number = 10;

let myVar1?: number;

let myVar2?: number = 10;

let myVar3: readonly number[] = [1, 2, 3];

let myVar4?: readonly number[] = [1, 2, 3];

let myVar5: readonly number[];

let myVar6?: readonly number[];

let myVar7 = 3 + 4;
