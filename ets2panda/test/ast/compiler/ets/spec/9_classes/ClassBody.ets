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
 * CHAPTER 9.2
 * classBody:
 *     '{'
 *        classBodyDeclaration* classInitializer? classBodyDeclaration*
 *     '}'
 *     ;
 * 
 * CHAPTER 9.1
 * classDeclaration:
 *     classModifier? 'class' identifier typeParameters?
 *        classExtendsClause? implementsClause? classBody
 *     ;
 * 
 * CHAPTER 9.2
 * classBodyDeclaration:
 *     annotationUsage?
 *     accessModifier?
 *     ( constructorDeclaration
 *     | classFieldDeclaration
 *     | classMethodDeclaration
 *     | classAccessorDeclaration
 *     )
 * 
 * CHAPTER 9.8
 * classInitializer:
 *     initializerBlock
 *     ;
 */

class ExampleClass1 {
    static initialized = false;
    static initializerBlock() {
        if (!ExampleClass1.initialized) {
            ExampleClass1.initialized = true;
        }
    }
}

class ExampleClass2 {
    constructor() {}
    static initialized = false;
    static initializerBlock() {
        if (!ExampleClass2.initialized) {
            ExampleClass2.initialized = true;
        }
    }
}

class ExampleClass3 {
    static initialized = false;
    static initializerBlock() {
        if (!ExampleClass3.initialized) {
            ExampleClass3.initialized = true;
        }
    }
    method(): void {}
}

class ExampleClass4 {
    constructor() { }
    static initialized = false;
    static initializerBlock() {
        if (!ExampleClass4.initialized) {
            ExampleClass4.initialized = true;
        }
    }
    method(): void {}
}

class ExampleClass5 {}

class ExampleClass6 {
    constructor() {}
}

class ExampleClass7 {
    constructor() {}
    method(): void {}
}
