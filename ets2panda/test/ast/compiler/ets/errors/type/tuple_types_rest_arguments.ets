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

let tuple: [number, string] = [4, "5"]

/* @@ label */bar(/* @@ label1 */tuple)

function bar(...tuple: [number, string]/* @@ label2 */) { }

/* @@@ label Error TypeError: No matching call signature for bar([Double, String]) */
/* @@@ label1 Error TypeError: Tuple types for rest arguments are not yet implemented */
/* @@@ label2 Error SyntaxError: Rest parameter should be of an array type. */
