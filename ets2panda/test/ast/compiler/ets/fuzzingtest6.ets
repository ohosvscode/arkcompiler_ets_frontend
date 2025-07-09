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

function foo(s: string) {
    let a1 = A.a;
    let a2 = B.a;
    switch (s) {
        case a1:
            break;
        case a2:
            break;
        default:
            break;
    }
}

/* @@? 17:14 Error TypeError: Unresolved reference A */
/* @@? 18:14 Error TypeError: Unresolved reference B */