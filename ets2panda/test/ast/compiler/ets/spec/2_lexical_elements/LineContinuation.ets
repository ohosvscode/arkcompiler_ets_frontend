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
 * CHAPTER 2.9.7
 * LineContinuation:
 *     '\\' [\r\n\u2028\u2029]+
 *     ;
 */

`This is an example of \\ra multiline string`;
`This is an example of \\na multiline string`;
`This is an example of \\u2028a multiline string`;
`This is an example of \\u2029a multiline string`;
`This is an example of \\r\r\ra multiline string`;
`This is an example of \\n\n\na multiline string`;
`This is an example of \\u2028\u2028\u2028a multiline string`;
`This is an example of \\u2029\u2029\u2029a multiline string`;
