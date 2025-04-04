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

class D {
    name_: string = "zz";
    get name(): string {
        return this.name_
    }
    get name/* @@ label */(): string {
        return this.name_
    }
}

/* @@@ label Error TypeError:  Function name is already declared. */
/* @@@ label Error TypeError: Duplicate accessor definition */
