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
 * classBodyDeclaration:
 *     annotationUsage?
 *     accessModifier?
 *     ( constructorDeclaration
 *     | classFieldDeclaration
 *     | classMethodDeclaration
 *     | classAccessorDeclaration
 *     )
 *     ;
 * 
 * CHAPTER 9.4
 * accessModifier:
 *     'private'
 *     | 'internal'
 *     | 'protected'
 *     | 'public'
 *     ;
 * 
 * CHAPTER 9.9
 *  constructorDeclaration:
 *     'native'? 'constructor' parameters throwMark? constructorBody?
 *     ;
 * 
 * CHAPTER 9.5
 * classFieldDeclaration:
 *     fieldModifier* variableDeclaration
 *     ;
 * 
 * CHAPTER 9.6
 * classMethodDeclaration:
 *     methodModifier* identifier typeParameters? signature block?
 *     ;
 * 
 * CHAPTER 9.7
 * classAccessorDeclaration:
 *     accessorModifier*
 *     ('get' identifier'('')'returnType block?
 *     |'set' identifier'('parameter')' block?
 *     )
 *     ;
 */

class ExampleClass1 {
    constructor() {}
}

class ExampleClass2 {
    static field: string = "This is a static field";
}

class ExampleClass3 {
    method(): void {}
}

class ExampleClass4 {
    get accessor(): number {
        return 0;
    }
}

@interface ClassPreamble {
    revision: number;
}

class MyClass1 {
    @ClassPreamble({
        revision: 2
    })
    static field: string = "This is a field";
}

class MyClass2 {
    @ClassPreamble({
        revision: 2
    })
        constructor() {}
}

class MyClass3 {
    @ClassPreamble({
        revision: 2
    })
    method(): void {}
}

class MyClass4 {
    @ClassPreamble({
        revision: 2
    })
    get accessor(): number {
        return 0;
    }
}

class X1 {
    public constructor() {}
}

class X2 {
    public field: string = "This is a field";
}

class X3 {
    public method(): void {}
}

class X4 {
    public get accessor(): number {
        return 0;
    }
}

class Y1 {
    @ClassPreamble({
        revision: 2
    })
    public constructor() {}
}

class Y2 {
    @ClassPreamble({
        revision: 2
    })
    static field: string = "This is a field";
}

class Y3 {
    @ClassPreamble({
        revision: 2
    })
    public method(): void {}
}

class Y4 {
    @ClassPreamble({
        revision: 2
    })
    public get accessor(): number {
        return 0;
    }
}
