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
 * CHAPTER 14.5
 * ambientNamespaceElementDeclaration:
 *     'export'?
 *     ( ambientConstantDeclaration
 *     | ambientFunctionDeclaration
 *     | ambientClassDeclaration
 *     | ambientInterfaceDeclaration
 *     | ambientNamespaceDeclaration
 *     |'const'?enumDeclaration
 *     | typeAlias
 *     )
 *     ;
 *
 * ambientConstantDeclaration:
 *     'const' ambientConstList';'
 *     ;
 *
 * ambientFunctionDeclaration:
 *     'function'identifier
 *     typeParameters?signature
 *     ;
 *
 * ambientClassDeclaration:
 *     'class' identifier typeParameters?
 *     classExtendsClause? implementsClause?
 *     '{' ambientClassBodyDeclaration* '}'
 *     ;
 *
 * ambientInterfaceDeclaration:
 *     'interface' identifier typeParameters?
 *     interfaceExtendsClause?
 *     '{' ambientInterfaceMember* '}'
 *     ;
 *
 * ambientNamespaceDeclaration:
 *     'namespace' identifier'{'ambientNamespaceElement* '}'
 *     ;
 *
 * enumDeclaration:
 *     'const'? 'enum' identifier '{' enumConstantList '}'
 *     ;
 *
 * typeAlias:
 *     'type' identifier typeParameters?'='type
 *     ;
 */

declare namespace MyNamespace {
    const namespaceElem1: number;
    function namespaceElem2(x:number): void;
    class namespaceElem3 {}
    interface namespaceElem4 {}
    namespace namespaceElem5 {}
    enum namespaceElem6 { Red, Green, Blue }
    const enum namespaceElem7 { Mon, Tue, Wed }
    type namespaceElem8 = number;

    export const namespaceElem9: number;
    export function namespaceElem10(x:number): void;
    export class namespaceElem11 {}
    export interface namespaceElem12 {}
    export namespace namespaceElem13 {}
    export enum namespaceElem14 { Red, Green, Blue }
    export const enum namespaceElem15 { Mon, Tue, Wed }
    export type namespaceElem16 = number;
}
