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
 * CHAPTER 2.6
 * UnicodeIDStart
 *     :Letter
 *     |['$']
 *     |'\\'UnicodeEscapeSequence
 *     ;
 *
 * Letter
 *     :UNICODE_CLASS_LU
 *     |UNICODE_CLASS_LL
 *     |UNICODE_CLASS_LT
 *     |UNICODE_CLASS_LM
 *     |UNICODE_CLASS_LO
 *     ;
 *
 * UnicodeEscapeSequence:
 *     'u' HexDigitHexDigitHexDigitHexDigit
 *     |'u''{'HexDigitHexDigit+'}'
 *     ;
 */

let myVar = 1;
let $Var = 1;
let \u00E9Var = 1;
