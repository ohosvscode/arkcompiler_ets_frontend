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

import {
    KNativePointer,
    KStringPtr as KString,
    KStringArrayPtr as KStringArray,
    Wrapper,
    withString,
    withStringArray,
    withStringResult,
    withStringArrayResult,
    toPtrArray,
} from '@koalaui/interop';
import { NativeObjectArrayDecoder } from './bridge'

export class NativeObjectWrapper extends Wrapper {
    private _context: KNativePointer;

    constructor(context: KNativePointer, instance: KNativePointer) {
        super(instance);
        this._context = context;
    }

    get context(): KNativePointer {
        return this._context;
    }

    get instance(): KNativePointer {
        return this.ptr;
    }
}

export function passString(str: string): KString {
    return withString(str, (it: string[]) => it);
}

export function passStringArray(strings: string[]): KStringArray {
    return withStringArray(strings, (it: string[]) => it);
}

export function passNaiveObjectArray<T extends Wrapper>(array: T[]): BigUint64Array {
    return toPtrArray(array)
}

export function acceptStringResult(str: KNativePointer): string {
    let ret = withStringResult(str);
    return ret !== undefined ? ret : '';
}

export function acceptStringArrayResult(arrayObject: KNativePointer): string[] {
    return withStringArrayResult(arrayObject);
}

export function acceptNativeObjectArrayResult<T extends Wrapper>(
    arrayObject: KNativePointer, factory: (instance: KNativePointer) => T): T[] {
    return new NativeObjectArrayDecoder().decode(arrayObject).map(factory);
}

export function acceptNativeObjectSetResult<T extends Wrapper>(
    arrayObject: KNativePointer, factory: (instance: KNativePointer) => T): Set<T> {
    let newSet = new Set<T>();
    new NativeObjectArrayDecoder().decode(arrayObject).forEach((instance: KNativePointer) => {
        newSet.add(factory(instance));
    });
    return newSet;
}
