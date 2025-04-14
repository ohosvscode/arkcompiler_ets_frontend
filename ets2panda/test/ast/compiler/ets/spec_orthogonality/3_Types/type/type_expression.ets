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
 * CHAPTER 3.4
 * type:
 *     annotationUsage?
 *     ( typeReference
 *     | 'readonly'? arrayType
 *     | 'readonly'? tupleType
 *     | functionType
 *     | functionTypeWithReceiver
 *     | unionType
 *     | StringLiteral
 *     )
 *     | '(' type ')'
 *     ;
 *
 * CHAPTER 7
 * expression: 
 *     primaryExpression
 *     | castExpression 
 *     | instanceOfExpression 
 *     | typeOfExpression 
 *     | nullishCoalescingExpression 
 *     | spreadExpression 
 *     | unaryExpression 
 *     | binaryExpression 
 *     | assignmentExpression 
 *     | conditionalExpression 
 *     | stringInterpolation 
 *     | lambdaExpression 
 *     | lambdaExpressionWithReceiver 
 *     | launchExpression 
 *     | awaitExpression
 *     ;
 */

function foo(a: number[]) {}
let test = launch foo([1, 2, 3]);
await test;
