/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

interface testInterface<T> {
    info(): string
    get(): T
    set(newValue: T): void
}

class implements1<Value> implements testInterface<Value> {
    private name: string
    private state: Value

    constructor(name: string, state: Value) {
        this.name = name
        this.state = state
    }

    info(): string {
        return this.name
    }

    get(): Value {
        return this.state
    }

    set(value: Value): void {
        this.state = value
    }
}

class extend1<Value> extends implements1<Value> {
    constructor(name: string, value: Value) {
        super(name, value)
    }
}

class extend2<Value> extends extend1<Value> {
    private value: Value | undefined = undefined
    private overType: string

    constructor(name: string, value: Value, overType: string = 'def') {
        super(name, value)
        this.overType = overType
    }

    override get(): Value {
        const state = super.get()
        const value = this.value
        return value ? value : state
    }

    override set(value: Value): void {
        super.set(value)
        this.value = undefined
    }

    update(value?: Value): void {
    }

    getOverType(): string {
        return this.overType;
    }
}

function main(): void {
    let e1 = new extend2<string>('e1','v1');
    let e2 = new extend2<string>('e2','v2','custom');
    assertEQ(e1.getOverType(), 'def')
    assertEQ(e2.getOverType(), 'custom')
}
