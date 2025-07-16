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
 * CHAPTER 17.13
 * trailingLambdaCall:
 *     ( objectReference '.' identifier typeArguments?
 *     | expression ('?.' | typeArguments)?
 *     )
 *     arguments block
 *     ;
 * 
 * CHAPTER 6.5.14
 * objectReference:
 *     typeReference
 *     |'super'
 *     | primaryExpression
 *     ;
 * 
 * CHAPTER 5.2.1
 * typeArguments:
 *     '<' type(','type)* '>'
 *     ;
 */

class A {
    methodOne(callback: () => void): void {
        callback();
    }
    methodTwo<T>(arg: T, callback: (result: T) => void): void {
        const result = arg;
        callback(result);
    }
}

let a = new A();

a.methodOne() {}

a.methodTwo<string>("Hi") {}

function add(x: number, y: number, callback: (result: number) => void) {
    const result = x + y;
    callback(result);
    return result;
}

function put<string>(x: string, callback: (result: string) => void): void {
    const result = x;
    callback(result);
}

add(1, 2) {}

a?.methodOne() {}

put<string>("Hello") {}
