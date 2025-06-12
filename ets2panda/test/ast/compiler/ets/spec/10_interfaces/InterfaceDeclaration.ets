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
 * CHAPTER 10.1
 * interfaceDeclaration:
 *     'interface' identifier typeParameters?
 *     interfaceExtendsClause? '{' interfaceMember* '}'
 *     ;
 * 
 * interfaceExtendsClause:
 *     'extends' interfaceTypeList
 *     ;
 * 
 * CHAPTER 10.3
 * interfaceMember:
 *     annotationUsage?
 *     ( interfaceProperty
 *     | interfaceMethodDeclaration
 *     )
 *     ;
 */

interface ExampleInterface1 {}

interface ExampleInterface2<T> {}

interface ExampleInterface3 extends ExampleInterface1 {}

interface ExampleInterface4 {
    property: string;
    method(param: number): void
}

interface ExampleInterface5<T> extends ExampleInterface1 {}

interface ExampleInterface6<T> {
    property: string;
    method(param: number): void
}

interface ExampleInterface7 extends ExampleInterface1 {}

interface ExampleInterface8 <T> extends ExampleInterface1 {
    property: string;
    method(param: number): void
}
