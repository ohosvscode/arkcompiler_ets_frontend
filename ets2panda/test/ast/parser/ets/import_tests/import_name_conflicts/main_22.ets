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

import {foo_1 as Foo, foo_1 as FOO} from "./imported_module_1.ets"
import {foo_1} from "./imported_module_1.ets"
import * as all1 from "./imported_module_1.ets"
import * as all2 from "./imported_module_1.ets"
import {foo_1} from "./imported_module_1.ets"
import {foo_1, foo_1} from "./imported_module_1.ets"
import {foo_1 as Foo, foo_1 as fooo} from "./imported_module_1.ets"
import * as all3 from "./imported_module_1.ets"

function main() : void {}

/* @@? 16:09 Warning Warning: 'Foo' is explicitly used with alias several times  */
/* @@? 16:23 Warning Warning: 'FOO' is explicitly used with alias several times  */
/* @@? 17:09 Warning Warning: 'foo_1' has already imported  */
/* @@? 19:08 Warning Warning: './imported_module_1.ets' has already imported  */
/* @@? 20:09 Warning Warning: 'foo_1' has already imported  */
/* @@? 21:09 Warning Warning: 'foo_1' has already imported  */
/* @@? 21:16 Warning Warning: 'foo_1' has already imported  */
/* @@? 22:09 Warning Warning: 'Foo' is explicitly used with alias several times  */
/* @@? 22:23 Warning Warning: 'fooo' is explicitly used with alias several times  */
/* @@? 23:08 Warning Warning: './imported_module_1.ets' has already imported  */
