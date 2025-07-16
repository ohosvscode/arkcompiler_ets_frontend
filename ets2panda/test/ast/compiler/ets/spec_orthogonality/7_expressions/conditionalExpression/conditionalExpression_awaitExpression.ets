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
 * CHAPTER 7.30
 * conditionalExpression:
 *     expression '?' expression ':' expression
 *     ;
 *
 * CHAPTER 17.16.2
 * awaitExpression:
 *     'await' expression
 *     ;
 */

async function foo(): Promise<number> {
    return 42.0;
}

async function bar(): Promise<number> {
    return 10.0;
}

async function main() {
    let promise = 5 > 4 ? foo() : bar();
    let result = await promise;
    let anotherResult = await (Math.random() > 0.5 ? foo() : bar());
}
