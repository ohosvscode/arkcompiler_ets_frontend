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
    public public_member(): int {
        return 10;
    }
    protected protected_member(): int {
        return 20;
    }
    private private_member(): int { // Subclasses can't override parent's private member
        return 30;
    }
}

interface Interface {
    public_member(): int;
    private private_member(): int {}
}

class Derived extends Base implements Interface {
    public override public_member(): int {
        return 1;
    }
    protected override protected_member(): int {
        return 2;
    }
}

function main() {
    let base: Base = new Base();
    let derived: Base = new Derived();
    arktest.assertEQ(base.public_member(), 10);
    arktest.assertEQ(derived.public_member(), 1);
}
