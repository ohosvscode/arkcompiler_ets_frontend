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
 * CHAPTER 9.9.2
 * constructorBody:
 *     '{' statement* constructorCall? statement* '}'
 *     ;
 * 
 * constructorCall:
 *     'this' arguments
 *     | 'super' arguments
 *     ;
 */

class ExampleClass1 {
    construct() {}
}

class ExampleClass2 {
    construct() {
        const value: number = 10;
    }
}

class ExampleClass3 {
    constructor() {
        const value: number = 9;
        const message: string = "message";
    }
}

class ExampleClass4 {
    public field: number;
    constructor(p: number) {
        const value: number = 9;
        this.field = p;
    }
}

class ExampleClass5 {
    public field: number;
    constructor(p: number) {
        this.field = p;
        const value: number = 9;
    }
}

class ExampleClass6 {
    public field: number;
    constructor(p: number) {
        const value: number = 9;
        this.field = p;
        const message: string = "message";
    }
}

class ExampleClass7 {
    public field: number;
    constructor(p: number) {
        this.field = p;
    }
}
