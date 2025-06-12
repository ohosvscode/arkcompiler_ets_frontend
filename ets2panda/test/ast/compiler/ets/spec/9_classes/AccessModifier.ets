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
 * CHAPTER 9.4
 * accessModifier:
 *     'private'
 *     | 'internal'
 *     | 'protected'
 *     | 'public'
 *     ;
 * 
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
 */

class ExampleClass {
    private secret: string = 'This is a secret';
    internal constructor() {}
    protected protectedMethod(): void {}
    public get revealSecret(): string {
        return this.secret;
    }
}
