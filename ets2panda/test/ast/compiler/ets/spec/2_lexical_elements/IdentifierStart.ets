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
 * IdentifierStart:
 *     UnicodeIDStart
 *     |'$'
 *     |'_'
 *     |'\\'EscapeSequence
 *     ;
 *
 * UnicodeIDStart
 *     :Letter
 *     |['$']
 *     |'\\'UnicodeEscapeSequence
 *     ;
 *
 * EscapeSequence:
 *     ['"bfnrtv0\\]
 *     | 'x' HexDigit HexDigit
 *     | 'u' HexDigit HexDigit HexDigit HexDigit
 *     | 'u' '{' HexDigit+ '}'
 *     | ~[1-9xu\r\n]
 *     ;
 */

let myVar = 1;
let $Var = 1;
let _Var = 1;
let \u0062Var = 1;
