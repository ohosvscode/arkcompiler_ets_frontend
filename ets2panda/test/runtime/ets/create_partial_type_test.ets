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

interface Foo {
    a: number;
    b: number;
    bar: string;
}

interface AAndFoo {
    a: number;
    foo: number;
}

type GenericFunction<T> = (sample: Partial<T>) => Partial<T>;

class ObjectContaining<T> {
    private fn: GenericFunction<T>;

    constructor(fn: GenericFunction<T>) {
        this.fn = fn;
    }

    public call<U extends Partial<T>>(sample: U): Partial<T> {
        return this.fn(sample);
    }
}

declare let cafoo: ObjectContaining<AAndFoo>;
declare let cfuu: ObjectContaining<Foo>;

function genericImpl<T>(sample: Partial<T>): Partial<T> {
    return sample;
}

class FunctionWrapper<T> {
    private fn: GenericFunction<T>;

    constructor(fn: GenericFunction<T>) {
        this.fn = fn;
    }

    public getFunction(): GenericFunction<T> {
        return this.fn;
    }
}

function createGenericFunction<T>(): GenericFunction<T> {
    return (sample: Partial<T>): Partial<T> => genericImpl(sample);
}

function adaptFoo<T>(): ObjectContaining<T> {
    const helper = new FunctionWrapper<T>(createGenericFunction<T>());
    return new ObjectContaining<T>(helper.getFunction());
}