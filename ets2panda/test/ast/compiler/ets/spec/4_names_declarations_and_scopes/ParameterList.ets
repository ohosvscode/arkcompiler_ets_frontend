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
 * CHAPTER 4.8.2
 * parameterList:
 *     parameter (',' parameter)* (',' restParameter)? ','? | restParameter ','?
 *     ;
 */

function greet(name: string): string {
    return "name";
}

function greet1(name: string,): string {
    return "name";
}

function add(x: number, y: number): number {
    return x + y;
}

function add1(x: number, y: number,): number {
    return x + y;
}

function sum(x: number, ...numbers: number[]): number {
    return 0;
}

function sum1(x: number, y: number, ...numbers: number[]): number {
    return 0;
}

function sum5(...numbers: number[]) {}
