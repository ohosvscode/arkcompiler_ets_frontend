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
 * CHAPTER 17.12.3
 * accessorWithReceiverDeclaration:
 *     'get' identifier '(' receiverParameter ')' returnTypeblock
 *     | 'set' identifier '(' receiverParameter ',' parameter ')' block
 *     ;
 */

class A {}
@interface ClassPreamble {
    revision: number[];
}
export default @ClassPreamble({ revision: [2] }) get test(this: A): number {
    return 0;
}
