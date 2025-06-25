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

class Base {
    public public_member() {}
    protected protected_member() {}
    private private_member() {}
}

class Derived extends Base {
    public override public_member() {}
    protected override protected_member() {}
    private override private_member/* @@ label */() {}
}

interface Interface {
    public_member();
    private private_member() {}
}

class Derived2 implements Interface {
    public override public_member() {}
    private override private_member/* @@ label1 */() {}
}

/* @@@ label Error TypeError: Method private_member(): void in Derived not overriding any method */
/* @@@ label1 Error TypeError: Method private_member(): void in Derived2 not overriding any method */
