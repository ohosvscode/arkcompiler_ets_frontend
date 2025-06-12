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
 *     objectReference ('.' | '?.') identifier typeArguments? arguments block?
 *     ;
 */

class MyClass {
    sayHello(a: number) {}
    sayHello1<T>(a: number) {}
    execute(action: () => void) {}
    execute1<T>(action: () => void) {}
}
let obj = new MyClass();
obj.sayHello(1);

obj.sayHello1<number>(1);

obj.execute(() => { console.log("Action executed"); });

obj.execute1<number>(() => { console.log("Action executed"); });

let obj1: MyClass | null = null;
obj1?.sayHello(1);

obj1?.sayHello1<number>(1);

obj1?.execute(() => { console.log("Action executed"); });

obj1?.execute1<number>(() => { console.log("Action executed"); });
