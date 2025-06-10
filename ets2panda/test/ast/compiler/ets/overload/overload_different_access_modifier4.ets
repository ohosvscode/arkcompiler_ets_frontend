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

class A{}
class B{}
class C{}
class TempAny{}

class Test1 {
    public foo111(a: A): A {
        return a;
    }
    public foo112(a: B): B {
        return a;
    }

    private overload foo{/* @@ label1 */foo111,/* @@ label2 */foo112}
}

/* @@@ label1 Error TypeError: Overload alias and overload method must have exactly the same modifiers (public, private, protected, and static) */
/* @@@ label2 Error TypeError: Overload alias and overload method must have exactly the same modifiers (public, private, protected, and static) */
