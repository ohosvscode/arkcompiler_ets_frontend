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
 * CHAPTER 14
 * ambientDeclaration:
 *     'declare'
 *     ( ambientConstantDeclaration
 *     | ambientFunctionDeclaration
 *     | ambientClassDeclaration
 *     | ambientInterfaceDeclaration
 *     | ambientNamespaceDeclaration
 *     | 'const'? enumDeclaration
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
 */

declare const ambientDec1: number;
declare function ambientDec2(x:number): void;
declare class AmbientDec3 {}
declare interface AmbientDec4 {}
declare namespace AmbientDec5 {}
declare enum AmbientDec6 { Red, Green, Blue }
declare const enum AmbientDec7 { Mon, Tue, Wed }
