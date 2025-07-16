/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * CHAPTER 7.5.3
 * recordLiteral:
 *     '{' keyValueSequence? '}'
 *     ;
 *
 * CHAPTER 9.8
 * classInitializer:
 *     initializerBlock
 *     ;
 */

class ExampleClass1 {
    static s1: Record<string, number> = {"John": 1, "Mary": 21};
    static s2: Record<string, number> = {"John": 1};
    static initializerBlock() {
        if (ExampleClass1.s1 == ExampleClass1.s2) {
            ExampleClass1.s1 = {"John": 1};
        }
    }
}
