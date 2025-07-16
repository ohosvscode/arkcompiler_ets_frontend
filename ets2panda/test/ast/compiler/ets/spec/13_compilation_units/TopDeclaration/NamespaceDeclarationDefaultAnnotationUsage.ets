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
 * CHAPTER 13.7
 * topDeclaration:
 *     ('export' 'default'?)?
 *      annotationUsage?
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
 * CHAPTER 4.6
 * typeDeclaration:
 *     classDeclaration
 *     | interfaceDeclaration
 *     | enumDeclaration
 *     | typeAlias
 *     ;
 * 
 * CHAPTER 4.7.1
 * variableDeclarations:
 *     'let' variableDeclarationList
 *     ;
 * 
 * CHAPTER 4.7.2
 * constantDeclarations:
 *     'const' constantDeclarationList
 *     ;
 * 
 * CHAPTER 4.8
 * functionDeclaration:
 *     modifiers? 'function' identifier
 *     typeParameters? signature block?
 *     ;
 * 
 * CHAPTER 17.12.1
 * functionWithReceiverDeclaration:
 *     'function' identifier typeParameters? signatureWithReceiver block
 *     ;
 * 
 * CHAPTER 17.12.3
 * accessorWithReceiverDeclaration:
 *     'get' identifier'('receiverParameter')'returnType block
 *     |'set' identifier'('receiverParameter','parameter')' block
 *     ;
 * 
 * CHAPTER 13.8
 * namespaceDeclaration:
 *     'namespace' qualifiedName
 *     '{' topDeclaration* initializerBlock?topDeclaration* '}'
 *     ;
 */

@interface ClassPreamble {
    revision: number;
}

export default @ClassPreamble({ revision: 2 }) namespace NS3 {}
