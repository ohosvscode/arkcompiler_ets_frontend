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
 * CHAPTER 10.3
 * interfaceMember:
 *     annotationUsage?
 *     ( interfaceProperty
 *     | interfaceMethodDeclaration
 *     )
 *     ;
 * 
 * CHAPTER 10.1
 * interfaceDeclaration:
 *     'interface' identifier typeParameters?
 *     interfaceExtendsClause? '{' interfaceMember* '}'
 *     ;
 */

@interface ClassPreamble {
    revision: number;
}

interface ExampleInterface1 {
    @ClassPreamble({
        revision: 2
    })
    property: string;
}

interface ExampleInterface2 {
    @ClassPreamble({
        revision: 2
    })
    method(param: number): void
}

interface ExampleInterface3 {
    property: string;
}

interface ExampleInterface4 {
    method(param: number): void
}
