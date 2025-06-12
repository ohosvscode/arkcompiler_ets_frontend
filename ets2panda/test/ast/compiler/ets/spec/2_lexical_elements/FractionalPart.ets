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
 * FractionalPart:
 *     DecimalDigit
 *     | DecimalDigit (DecimalDigit |'_')* DecimalDigit
 *     ;
 *
 * DecimalDigit:
 *     [0-9]
 *     ;
 */

3.3;
4.68;
4.6_6_8;
4.6_648;
4.63648;
4.636_8;
4.63_48;
