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
 * CHAPTER 7.14
 * newClassInstance:
 *     'new' typeArguments? typeReference arguments?    
 *     ;
 */

class GenericClass<T> {
    constructor(p: number) {}
}
let instance1 = new GenericClass<number>(5);

class GenericClass1<T> {}
let instance2 = new GenericClass1<number>();

class GenericClass2 {
    constructor(p: number) {}
}
let instance3 = new GenericClass2(5);

class GenericClass3 {}
let instance4 = new GenericClass3();
