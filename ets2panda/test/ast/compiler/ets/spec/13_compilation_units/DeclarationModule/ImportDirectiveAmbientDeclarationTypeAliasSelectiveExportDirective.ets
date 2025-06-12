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
 * CHAPTER 13.5
 * declarationModule:
 *     importDirective*
 *     ('export'?ambientDeclaration
 *     |'export'?typeAlias
 *     | selectiveExportDirective
 *     )*
 *     ;
 * 
 * CHAPTER 13.3
 * importDirective:
 *     'import' allBinding|selectiveBindings|defaultBinding|typeBinding
 *     'from' importPath
 *     ;
 * 
 * CHAPTER 13.12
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
 * CHAPTER 4.6.1
 * typeAlias:
 *     'type' identifier typeParameters?'='type
 *     ;
 * 
 * CHAPTER 13.9.1
 * 'export' selectiveBindings
 *     ;
 */

import { MyClass1 } from "../SeparateModuleDeclaration/TopDeclarationTopLevelStatementsExportDirective";

import { MyInterface1 } from "../SeparateModuleDeclaration/TopDeclarationTopLevelStatementsExportDirective";

import { MyInterface2 } from "../SeparateModuleDeclaration/TopDeclarationTopLevelStatementsExportDirective";

declare enum Color { Red };

declare enum Digit { One,Two };

export declare enum Fruit { Apple };

type numberExample = number;

type boolExample = boolean;

export type stringExample = string;

export { Color };

export { Digit };

export { numberExample };
