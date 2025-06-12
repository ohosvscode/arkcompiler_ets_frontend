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
 *     |'readonly'? arrayType
 *     |'readonly'? tupleType
 *     | functionType
 *     | functionTypeWithReceiver
 *     | unionType
 *     | StringLiteral
 *     )
 *     |'('type')'
 *     ;
 *
 * annotationUsage:
 *     '@' qualifiedName annotationValues?
 *     ;
 *
 * typeReference:
 *     typeReferencePart('.'typeReferencePart)*
 *     | identifier'!'
 *     ;
 *
 * arrayType:
 *     type '[' ']'
 *     ;
 *
 * tupleType:
 *     '[' (type (',' type)* ','?)? ']'
 *     ;
 *
 * functionType:
 *     '(' ftParameterList? ')' ftReturnType
 *     ;
 *
 * functionTypeWithReceiver:
 *     '(' receiverParameter(','ftParameterList)?')'ftReturnType
 *     ;
 *
 * unionType:
 *     type('|'type)*
 *     ;
 *
 * StringLiteral:
 *     '"' DoubleQuoteCharacter* '"'
 *     | '\'' SingleQuoteCharacter* '\''
 *     ;
 */

let type1: string;
let type2: number[];
let type3: readonly number[];
let type4: [];
let type5: readonly [];
let type6: () => void;
class MyClass {}
type type7 = (this: MyClass) => boolean;
type type8 = int | double;
let type9: "xyz";
let type10: (number | string)[];

@Retention("SOURCE")
@interface TypeAnnotation {}
let type11: @TypeAnnotation() string;
let type12: @TypeAnnotation() number[];
let type13: readonly @TypeAnnotation() number[];
let type14: @TypeAnnotation() [];
let type15: readonly @TypeAnnotation() [];
let type16: @TypeAnnotation() () => void;
type type17 = @TypeAnnotation() (this: MyClass) => boolean;
type type18 = @TypeAnnotation() (int | double);
let type19: @TypeAnnotation() "xyz";
let type20: @TypeAnnotation() (number | string)[];
