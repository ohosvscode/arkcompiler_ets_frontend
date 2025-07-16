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
 * CHAPTER 14.4
 * ambientInterfaceDeclaration:
 *     'interface' identifier typeParameters?
 *     interfaceExtendsClause?
 *     '{' ambientInterfaceMember* '}'
 *     ;
 *
 * identifier: Identifier;
 *
 * typeParameters:
 *     '<' typeParameterList '>'
 *     ;
 *
 * interfaceExtendsClause:
 *     'extends' interfaceTypeList
 *     ;
 *
 * ambientInterfaceMember
 *     : interfaceProperty
 *     | interfaceMethodDeclaration
 *     | ambientIndexerDeclaration
 *     | ambientCallSignatureDeclaration
 *     | ambientIterableDeclaration
 *     ;
 */

interface InterfaceExample { foo() {} }

declare interface AmbientInterface1<T> extends InterfaceExample {
    method(param: T): void;
}

declare interface AmbientInterface2 extends InterfaceExample {
    method(param: string): void;
}

declare interface AmbientInterface3<T> {
    method(param: T): void;
}

declare interface AmbientInterface4 {
    method(param: string): void;
}

declare interface AmbientInterface5<T> extends InterfaceExample {}

declare interface AmbientInterface6 extends InterfaceExample {}

declare interface AmbientInterface7<T> {}

declare interface AmbientInterface8 {}
