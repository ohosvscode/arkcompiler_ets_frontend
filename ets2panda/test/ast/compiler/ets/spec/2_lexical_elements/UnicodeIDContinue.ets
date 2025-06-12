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
 * UnicodeIDContinue
 *     :UnicodeIDStart
 *     |UnicodeDigit
 *     |'\u200C'
 *     |'\u200D'
 *     ;
 *
 * UnicodeIDStart
 *     :Letter
 *     |['$']
 *     |'\\'UnicodeEscapeSequence
 *     ;
 *
 * UnicodeDigit
 *     :UNICODE_CLASS_ND
 *     ;
 */

let $$ = 3;
let $\u0967 = 3;
let $\u200C = 3;
let $\u200D = 3;
