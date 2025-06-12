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
 * ambientClassDeclaration:
 *     'class' identifier typeParameters?
 *     classExtendsClause? implementsClause?
 *     '{' ambientClassBodyDeclaration* '}'
 *     ;
 *
 * identifier: Identifier;
 *
 * typeParameters:
 *     '<' typeParameterList '>'
 *     ;
 *
 * classExtendsClause:
 *     'extends' typeReference
 *     ;
 *
 * implementsClause:
 *     'implements' interfaceTypeList
 *     ;
 *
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
 */

interface I1 { foo() {} }

declare class AmbientClass1 {
    static name: string;
    readonly age: number;
    static gender: string;
}

declare class AmbientClass2 implements I1 {
    static name: string;
    readonly age: number;
    static gender: string;
}

declare class AmbientClass3 extends AmbientClass1 {
    static name: string;
    readonly age: number;
    static gender: string;
}

declare class AmbientClass4 extends AmbientClass2 implements I1 {
    static name: string;
    readonly age: number;
    static gender: string;
}

declare class AmbientClass5<T> {
    static name: string;
    readonly age: number;
    static gender: T;
}

declare class AmbientClass6<T> implements I1 {
    static name: string;
    readonly age: number;
    static gender: T;
}

declare class AmbientClass7<T> extends AmbientClass3 {
    static name: string;
    readonly age: number;
    static gender: T;
}

declare class AmbientClass8<T> extends AmbientClass1 implements I1 {
    static name: string;
    readonly age: number;
    static gender: string;
}

declare class AmbientClass9 {}

declare class AmbientClass10 implements I1 {}

declare class AmbientClass11 extends AmbientClass9 {}

declare class AmbientClass12 extends AmbientClass10 implements I1 {}

declare class AmbientClass13<T> {}

declare class AmbientClass14<T> implements I1 {}

declare class AmbientClass15<T> extends AmbientClass11 {}

declare class AmbientClass16<T> extends AmbientClass9 implements I1 {}
