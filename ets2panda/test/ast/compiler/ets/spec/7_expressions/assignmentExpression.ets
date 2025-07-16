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
 * CHAPTER 7.29
 * assignmentExpression: 
 *     lhsExpression assignmentOperator rhsExpression
 *     ;
 * 
 * assignmentOperator: 
 *     '='
 *     | '+=' | '-=' | '*=' | '=' | '%='
 *     | '<<=' | '>>=' | '>>>='
 *     | '&=' | '|=' | '^='
 *     ;
 * 
 * lhsExpression:
 *     expression
 *     ;
 * 
 * rhsExpression:
 *     expression
 *     ;
 */

let a7 = 5;
let b7 = 3;
let c7 = -5;
a7 = 3;
a7 += b7;
a7 -= b7;
a7 *= b7;
a7 /= b7;
a7 %= b7;
a7 <<= b7;
a7 >>= b7;
c7 >>>= b7;
a7 |= b7;
a7 ^= b7;
