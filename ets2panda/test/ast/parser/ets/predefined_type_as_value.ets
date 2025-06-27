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

function fNumber(a: number) { }

function fString(a: string) { }

fNumber(number)
fString(string)

function fNumberArray(a: number[]) { }

function fStringArray(a: string[]) { }

fNumberArray(number[])
fStringArray(string[])

new Promise<number[]>((resolve)=>{
    resolve(number[]);
})

new Promise<string[]>((resolve)=>{
    resolve(string[]);
})

/* @@? 20:9 Error SyntaxError: number is a predefined type, cannot be used as a value */
/* @@? 21:9 Error SyntaxError: string is a predefined type, cannot be used as a value */
/* @@? 27:14 Error SyntaxError: number is a predefined type, cannot be used as a value */
/* @@? 28:14 Error SyntaxError: string is a predefined type, cannot be used as a value */
/* @@? 31:13 Error SyntaxError: number is a predefined type, cannot be used as a value */
/* @@? 35:13 Error SyntaxError: string is a predefined type, cannot be used as a value */
