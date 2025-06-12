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
 * CHAPTER 14.3
 * ambientClassBodyDeclaration:
 *     ambientAccessModifier?
 *     ( ambientFieldDeclaration
 *     | ambientConstructorDeclaration
 *     | ambientMethodDeclaration
 *     | ambientAccessorDeclaration
 *     | ambientIndexerDeclaration
 *     | ambientCallSignatureDeclaration
 *     | ambientIterableDeclaration
 *     )
 *     ;
 *
 * ambientAccessModifier:
 *     'public'|'protected'
 *     ;
 *
 * ambientFieldDeclaration:
 *     ambientFieldModifier* identifier':' type
 *     ;
 *
 * ambientConstructorDeclaration:
 *     'constructor' parameters throwMark?
 *     ;
 *
 * ambientMethodDeclaration:
 *     ambientMethodModifier* identifier signature
 *     ;
 *
 * ambientAccessorDeclaration:
 *     ambientMethodModifier*
 *     ('get' identifier'('')'returnType
 *     |'set' identifier'('parameter')'
 *     )
 *     ;
 *
 * ambientIndexerDeclaration:
 *     'readonly'? '[' identifier ':' indexType ']' returnType
 *     ;
 *
 * ambientCallSignatureDeclaration:
 *     signature
 *     ;
 *
 * ambientIterableDeclaration:
 *     '[Symbol.iterator]' '(' ')' returnType
 *     ;
 */

class CIterator implements Iterator<string> {
    index = 0
    base: AmbientClass1
    constructor(base: AmbientClass1) {
        this.base = base
    }
    next(): IteratorResult<string> {
        return {
            done: true,
            value: undefined
        }
    }
}

declare class AmbientClass1 {
    public static name: string;
    public constructor();
    public getName(): string;
    public get name(): string;
    public [index: number]: number;
    public $_invoke(a: number): number;
    public $_iterator(): CIterator;

    static age: number;
    constructor(age: number);
    getAge(): number;
    get age(): number;
}

declare class AmbientClass2 {
    [index: number]: number;
}

declare class AmbientClass3 {
    $_invoke(a: number): number;
}

declare class AmbientClass4 {
    $_iterator(): CIterator;
}
