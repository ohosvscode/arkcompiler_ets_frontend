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
 * CHAPTER 8.15
 * tryStatement:
 *     'try' block catchClauses finallyClause?
 *     ;
 * 
 * catchClauses:
 *     typedCatchClause* catchClause?
 *     ;
 * 
 * finallyClause:
 *     'finally' block
 *     ;
 * 
 * CHAPTER 8.15.2
 * finallyClause:
 *     'finally' block
 *     ;
 */

function processOne(a: number): number {
    const r = new SomeResource();
    try {
        const res = checkInput(a);
        return res;
    } catch (error) {
        return -1;
    } finally {
        r.close();
    }
}

function processTwo(a: number): number {
    try {
        const res = checkInput(a);
        return res;
    } catch (error) {
        return -1;
    }
}

function checkInput(input: number): number {
    if (input < 0) {
        throw new Error();
    }
    return input;
}

class SomeResource {
    close() {}
}
