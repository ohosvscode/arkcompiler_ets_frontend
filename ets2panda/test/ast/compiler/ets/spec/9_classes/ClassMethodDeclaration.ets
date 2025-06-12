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
 * CHAPTER 9.6
 * classMethodDeclaration:
 *     methodModifier* identifier typeParameters? signature block?
 *     ;
 * 
 * methodModifier:
 *     'abstract'
 *     | 'static'
 *     | 'final'
 *     | 'override'
 *     | 'native'
 *     | 'async'
 *     ;
 */

class ExampleClass1 {
    method(): void {}
}

class ExampleClass2 {
    static method(): void {}
}

class ExampleClass3 {
    genericMethod<T, U>(param1: T, param2: U): void {}
}

class ExampleClass4 {
    add(a: number, b: number): number {
        return a + b;
    }
}

class C1 {
    static genericMethod<T, U>(param1: T, param2: U): void {}
}

class C2 {
    static add(a: number, b: number): number {
        return a + b;
    }
}

class C3 {
    method<T, U>(a: T, b: U): number {
        return 0;
    }
}

class C4 {
    static method<T, U>(a: T, b: U): number {
        return 0;
    }
}
