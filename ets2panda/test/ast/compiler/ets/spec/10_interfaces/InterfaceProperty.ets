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
 * CHAPTER 10.5
 * interfaceProperty:
 *     'readonly'? identifier '?'? ':' type
 *     | 'get' identifier '(' ')' returnType
 *     | 'set' identifier '(' parameter ')'
 *     ;
 */

interface ExampleInterface1 {
    readonly name: string;
}

interface ExampleInterface2 {
    name?: string; 
}

interface ExampleInterface3 {
    name: string;
}

interface ExampleInterface4 {
    readonly name?: string;
}

interface ExampleInterface5 {
    get getMethod(): number
}

interface ExampleInterface6 {
    set setMethod(index: number)
}
