/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// 1.2

'use static'
import { foo1 } from './normal'
import { foo2 } from './interprocedual'
import { foo3 } from './cycle'
import { foo4 } from './exceed_limit'
import { foo5 } from './cycle2'
import { foo6, JSType } from './jstype'
import { foo7 } from './field'

class X {
    name: string = ""
    data: number = 0
}

foo1(new X())
foo2(new X())
foo3(new X())
foo4(new X())
foo5(new X())
foo6(new JSType())
foo7(new X())