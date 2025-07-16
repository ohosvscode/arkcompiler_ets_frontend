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
 * CHAPTER 2.9.2
 * HexIntegerLiteral:
 *     '0'[xX] (HexDigit
 *     |HexDigit (HexDigit|'_')* HexDigit
 *     )
 *     ;
 *
 * HexDigit:
 *     [0-9a-fA-F]
 *     ;
 */

0xF;
0xAa;
0xA_8_a;
0xA_8da;
0xA38da;
0xA38_a;
0xA3_da;
0XF;
0XAa;
0XA_8_a;
0XA_8da;
0XA38da;
0XA38_a;
0XA3_da;
