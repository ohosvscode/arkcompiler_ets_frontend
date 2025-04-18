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
 * CHAPTER 7.5
 * objectLiteral:
 *     '{' valueSequence? '}'
 *     ;
 *
 * CHAPTER 17.3
 * newArrayInstance:
 *     'new' arrayElementType dimensionExpression+ (arrayElement)?
 *     ;
 */

class S {
    s: number[] = [];
}
let a: S = {s: new number[1]};
a.s[0] = 1;
