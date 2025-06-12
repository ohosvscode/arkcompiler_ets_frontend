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
 * CHAPTER 2.9.3
 * FloatLiteral:
 *     DecimalIntegerLiteral'.' FractionalPart? ExponentPart?FloatTypeSuffix?
 *     |'.'FractionalPart ExponentPart? FloatTypeSuffix?
 *     | DecimalIntegerLiteral ExponentPart FloatTypeSuffix?
 *     ;
 *
 * ExponentPart:
 *     [eE][+-]?DecimalIntegerLiteral
 *     ;
 *
 * FractionalPart:
 *     DecimalDigit
 *     | DecimalDigit (DecimalDigit |'_')* DecimalDigit
 *     ;
 *
 * FloatTypeSuffix:
 *     'f'
 *     ;
 */

3.;
63.e+10;
4.4;
22.83E-4;
3.f;
3.33_33f;
66.e8f;
24.6_777E9f;
.3;
.4e6;
.4e6f;
.8f;
3e2;
3e2f;
