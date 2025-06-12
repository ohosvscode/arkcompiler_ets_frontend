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
 * CHAPTER 17.12.5
 * lambdaExpressionWithReceiver:
 *     annotationUsage? typeParameters?
 *     '(' receiverParameter(','lambdaParameterList)?')'
 *     returnType? throwMark?'=>' lambdaBody
 *     ;
 * 
 * CHAPTER 17.12.1
 * receiverParameter:
 *     annotationUsage? 'this' ':' type
 *     ;
 * 
 * CHAPTER 7.32
 * lambdaParameterList:
 *     lambdaParameter(','lambdaParameter)* (','restParameter)?','?
 *     | restParameter','?
 *     ;
 * 
 * lambdaBody:
 *     expression | block
 *     ;
 */

class A {}

@Retention("SOURCE")
@interface MyAnnotation {}

let result1 = (this: A) => {};

let result2 = @MyAnnotation (this: A) => {};

let result3 = (this: A, x: number) => {};

let result4 = (this: A): number => { return 0; };

let result5 = (this: A) throws => {};

let result6 = @MyAnnotation (this: A, x: number) => {};

let result7 = @MyAnnotation (this: A): number => { return 0; };

let result8 = @MyAnnotation (this: A) throws => {};

let result9 = (this: A, x: number): number => { return 0; };

let result10 = (this: A, x: number) throws => {};

let result11 = (this: A): number throws => { return 0; };

let result12 = @MyAnnotation (this: A, x: number): number => { return 0; };

let result13 = @MyAnnotation (this: A, x: number) throws => {};

let result14 = @MyAnnotation (this: A): number throws => { return 0; };

let result15 = (this: A, x: number): number throws => { return 0; };

let result16 = @MyAnnotation (this: A, x: number): number throws => { return 0; };
