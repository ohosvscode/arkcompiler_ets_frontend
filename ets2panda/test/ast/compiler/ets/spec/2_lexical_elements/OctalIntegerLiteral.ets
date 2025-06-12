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
 * OctalIntegerLiteral:
 *     '0'[oO]( OctalDigit
 *     |OctalDigit(OctalDigit|'_')* OctalDigit)
 *     ;
 *
 *     OctalDigit:
 *     [0-7]
 *     ;
 */

0o1;
0o13;
0o1_6_7;
0o1_647;
0o13647;
0o136_7;
0o13_47;
0O1;
0O13;
0O1_6_7;
0O1_647;
0O13647;
0O136_7;
0O13_47;
