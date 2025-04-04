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
class A {
    abstract a1: number
    final a2: number
    async a3: number
    native a4: number
}

class B {
    abstract native b1: number
    abstract final b2: number
}

/* @@? 16:14 Error TypeError: Field 'a1' has illegal modifier 'abstract'. */
/* @@? 17:11 Error TypeError: Field 'a2' has illegal modifier 'final'. */
/* @@? 18:11 Error TypeError: Field 'a3' has illegal modifier 'async'. */
/* @@? 19:12 Error TypeError: Field 'a4' has illegal modifier 'native'. */
/* @@? 23:21 Error TypeError: Field 'b1' has illegal modifier 'abstract'. */
/* @@? 23:21 Error TypeError: Field 'b1' has illegal modifier 'native'. */
/* @@? 24:20 Error TypeError: Field 'b2' has illegal modifier 'abstract'. */
/* @@? 24:20 Error TypeError: Field 'b2' has illegal modifier 'final'. */
