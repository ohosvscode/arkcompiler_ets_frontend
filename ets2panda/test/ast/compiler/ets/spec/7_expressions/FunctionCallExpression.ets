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
 * CHAPTER 7.11
 * functionCallExpression:
 *     expression ( '?.' | typeArguments)? arguments block?
 *     ;
 */

class Person {
    sayHello() {}
}
let person1 = new Person();
person1.sayHello();

class MyClass1 {
    static identity<T>(arg: T): T {
        return arg;
    }
}
let result = MyClass1.identity<string>("Hello, World!");

class MyClass2 {
    execute<T>(callback: () => T): T {
        return callback();
    }
}
let myInstance1 = new MyClass2();
myInstance1.execute<string>(() => {
    return "Block executed";
});

let person2: Person | null = null;
person2?.sayHello();

class MyClass3 {
    execute(callback: () => void) {
        callback?.();
    }
}
let myInstance2: MyClass3 | null = null;
myInstance2?.execute(() => {});

class MyClass4 {
    execute(callback: () => void): void {
        callback();
    }
}
let myInstance3 = new MyClass4();
myInstance3.execute(() => {});
