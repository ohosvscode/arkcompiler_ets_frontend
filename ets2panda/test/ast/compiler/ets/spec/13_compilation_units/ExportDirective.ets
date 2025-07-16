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
 * CHAPTER 13.9
 * exportDirective:
 *     selectiveExportDirective
 *     | singleExportDirective
 *     | exportTypeDirective
 *     | reExportDirective
 *     ;
 * 
 * CHAPTER 13.9.1
 * selectiveExportDirective:
 *     'export' selectiveBindings
 *     ;
 * 
 * CHAPTER 13.9.2
 * singleExportDirective:
 *     'export' 'default'? identifier
 *     ;
 * 
 * CHAPTER 13.9.3
 * exportTypeDirective:
 *     'export' 'type' selectiveBindings
 *     ;
 * 
 * CHAPTER 13.9.4
 * reExportDirective:
 *     'export' ('*' | selectiveBindings) 'from' importPath
 *     ;
 */

class Class1 {}

class Class2 {}

class Class3 {}

export { Class1 };

export Class2;

export type { Class3 };

export * from './SeparateModuleDeclaration/TopDeclarationTopLevelStatementsExportDirective';
