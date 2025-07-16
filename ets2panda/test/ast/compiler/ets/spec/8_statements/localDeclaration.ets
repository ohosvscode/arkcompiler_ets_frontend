/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * CHAPTER 8.4
 * localDeclaration:
 *     annotationUsage?
 *     ( variableDeclaration
 *     | constantDeclaration
 *     | typeDeclaration
 *     )
 *     ;
 */

@Retention("SOURCE") 
@interface MyAnnotation {}

@MyAnnotation let a = 10;

let b = "a";

@MyAnnotation const c = 20;

const d = 20;

@MyAnnotation type Vector1 = number[];

type Vector2 = number[];
