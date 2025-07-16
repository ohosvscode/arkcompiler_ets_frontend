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
 * CHAPTER 13.8
 * namespaceDeclaration:
 *     'namespace' qualifiedName
 *     '{' topDeclaration* initializerBlock? topDeclaration* '}'
 *     ;
 * 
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
 * CHAPTER 15.10
 * initializerBlock:
 *     'static' block'static' block
 *     ;
 */

namespace NS1 {
    let a: number;
}

namespace NS2 {
    class ExampleClass {
        static initialized = false;
        static initializerBlock() {
            if (!ExampleClass.initialized) {
                ExampleClass.initialized = true;
            }
        }
    }
}

namespace NS3 {
    let b: number;
    class ExampleClass {
        static initialized = false;
        static initializerBlock() {
            if (!ExampleClass.initialized) {
                ExampleClass.initialized = true;
            }
        }
    }
}

namespace NS4 {
    let c: number;
    let d: number;
}

namespace NS5 {
    class ExampleClass {
        static initialized = false;
        static initializerBlock() {
            if (!ExampleClass.initialized) {
                ExampleClass.initialized = true;
            }
        }
    }
    let e: number;
}

namespace NS6 {
    let f: number;
    class ExampleClass {
        static initialized = false;
        static initializerBlock() {
            if (!ExampleClass.initialized) {
                ExampleClass.initialized = true;
            }
        }
    }
    let g: number;
}

namespace NS7 {}
