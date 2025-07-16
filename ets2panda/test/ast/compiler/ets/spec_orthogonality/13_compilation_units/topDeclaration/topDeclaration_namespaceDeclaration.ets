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
 * CHAPTER 13.7
 * topDeclaration:
 *     ('export' 'default'?)?
 *     annotationUsage?
 *     ( typeDeclaration
 *     | variableDeclarations
 *     | constantDeclarations
 *     | functionDeclaration
 *     | functionWithReceiverDeclaration
 *     | accessorWithReceiverDeclaration
 *     | namespaceDeclaration
 *     )
 *     ;
 *
 * CHAPTER 13.8
 * namespaceDeclaration:
 *     'namespace' qualifiedName
 *     '{' topDeclaration* initializerBlock? topDeclaration* '}'
 *     ;
 */

namespace NS1 {
    export let a: number = 1.1;

    export class TestClass {
        static initializedValue: number;

        static {
            console.log("Class is being initialized.");
            TestClass.initializedValue = NS1.a * 10;
            console.log("Initialized Value:", TestClass.initializedValue);
        }

        static getInitializedValue(): number {
            return TestClass.initializedValue;
        }
    }
}
