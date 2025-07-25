/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

let a: boolean = false;

switch (a/* @@ label */] {
    case true:
    case false:
        console.log("aaaaaa")
    default:
        console.log("bbb")
}

/* @@? 18:9 Error Semantic error ESE0162: Incompatible types. Found: boolean, required: char , byte , short , int, long , Char , Byte , Short , Int, Long , String or an enum type */
/* @@@ label Error Syntax error ESY0230: Expected ')', got ']'. */
/* @@@ label Error Syntax error ESY0230: Expected '{', got ']'. */
