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
 * CHAPTER 7.10
 * methodCallExpression:
 *     objectReference (. | ?.) identifier typeArguments? arguments block?
 *     ;
 *
 * CHAPTER 8.13
 * switchStatement:
 *     (identifier ':')? 'switch' '(' expression ')' switchBlock
 *     ;
 */

class A {
    method(arg1: number[], arg2: string): int {
        console.log(`arg1: ${arg1}, arg2: ${arg2}`);
        return 1;
    }
}
const instance = new A();
switch (instance.method([1, 2, 3], "Hello")) {
    case 1:
        console.log("Case 1");
        break;
    default:
        console.log("Default case");
}
