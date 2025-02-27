/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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
    KNativePointer as KPtr,
    KInt,
    InteropNativeModule,
} from "@koalaui/interop"
import * as path from "path"

export class InteropNativeModuleWrapper {
    _StringLength(ptr: KPtr): KInt {
        throw InteropNativeModule._StringLength(ptr);
    }
    _StringData(ptr: KPtr, buffer: KPtr, length: KInt): void {
        InteropNativeModule._StringData(ptr, buffer, length);
    }
    _GetStringFinalizer(): KPtr {
        throw new Error("Not implemented")
    }
    _InvokeFinalizer(ptr: KPtr, finalizer: KPtr): void {
        InteropNativeModule._InvokeFinalizer(ptr, finalizer);
    }
    _GetPtrVectorSize(ptr: KPtr): KInt {
        return InteropNativeModule._GetPtrVectorSize(ptr);
    }
    _GetPtrVectorElement(ptr: KPtr, index: KInt): KPtr {
        return InteropNativeModule._GetPtrVectorElement(ptr, index);
    }
}

export function initInterop(): InteropNativeModuleWrapper {
    // registerNativeModuleLibraryName("InteropNativeModule", path.join(__dirname, "../native/build/es2panda"))
    const instance = new InteropNativeModuleWrapper()
    // loadNativeModuleLibrary("InteropNativeModule", instance)
    return instance
}
