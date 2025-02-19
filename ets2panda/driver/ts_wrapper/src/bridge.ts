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

import { int32 } from "@koalaui/common";
import {
    Access,
    ArrayDecoder,
    CallbackRegistry,
    NativeStringBase,
    nullptr,
    KNativePointer,
    providePlatformDefinedData,
    withByteArray,
    registerLoadedLibrary,
    registerNativeModule,
    InteropNativeModule,
    KStringPtr as KString,
} from "@koalaui/interop";
import { Es2panda } from './generated/bridge';
import * as path from "path";

function loadNativeLibrary(name: string): Record<string, object> {
    if ((globalThis as any).requireNapi) {
        return (globalThis as any).requireNapi(name, true);
    } else {
        return eval(`let exports = {}; process.dlopen({ exports }, path.resolve("${name}" + ".node"), 2); exports`);
    }
}

class BridgeHelper {
    static _SetPandaSdkPath(pandaSdkPath: KString): void {
        throw new Error("Not implemented");
    }
    static _FinalizeNativeObjectArray(array: KNativePointer): void {
        throw new Error("Not implemented");
    }
}

export class Bridge {
    private static _es2panda: Es2panda | undefined;

    private static initEs2panda(): Es2panda {
        // Load native library
        registerLoadedLibrary(loadNativeLibrary(path.resolve(__dirname, "native", "es2panda")));

        // Call interop interface to set panda SDK path
        registerNativeModule("BridgeHelper", BridgeHelper);
        BridgeHelper._SetPandaSdkPath(path.resolve(__dirname, "..", "node_modules", "@panda", "sdk"));

        const instance = new Es2panda();
        registerNativeModule("Es2panda", instance);
        return instance;
    }

    static get es2panda(): Es2panda {
        if (Bridge._es2panda === undefined) {
            Bridge._es2panda = Bridge.initEs2panda();
        }
        return Bridge._es2panda;
    }
}

class NativeString extends NativeStringBase {
    constructor(ptr: KNativePointer) {
        super(ptr);
    }
    protected bytesLength(): int32 {
        return InteropNativeModule._StringLength(this.ptr);
    }
    protected getData(data: Uint8Array): void {
        withByteArray(data, Access.WRITE, (dataPtr: KNativePointer) => {
            InteropNativeModule._StringData(this.ptr, dataPtr, data.length);
        });
    }
    close(): void {
        InteropNativeModule._InvokeFinalizer(this.ptr, InteropNativeModule._GetStringFinalizer());
        this.ptr = nullptr;
    }
}

export class NativeObjectArrayDecoder extends ArrayDecoder<KNativePointer> {
    getArraySize(blob: KNativePointer) {
        return InteropNativeModule._GetPtrVectorSize(blob);
    }
    disposeArray(blob: KNativePointer): void {
        BridgeHelper._FinalizeNativeObjectArray(blob);
    }
    getArrayElement(blob: KNativePointer, index: int32): KNativePointer {
        return InteropNativeModule._GetPtrVectorElement(blob, index);
    }
}

class NativeStringArrayDecoder extends ArrayDecoder<NativeStringBase> {
    getArraySize(blob: KNativePointer) {
        return InteropNativeModule._GetPtrVectorSize(blob);
    }
    disposeArray(blob: KNativePointer): void {
        BridgeHelper._FinalizeNativeObjectArray(blob);
    }
    getArrayElement(blob: KNativePointer, index: int32): NativeStringBase {
        return new NativeString(InteropNativeModule._GetPtrVectorElement(blob, index));
    }
}

// call provide function to set platform defined data
providePlatformDefinedData({
    nativeString(ptr: KNativePointer): NativeStringBase {
        return new NativeString(ptr);
    },
    nativeStringArrayDecoder(): ArrayDecoder<NativeStringBase> {
        return new NativeStringArrayDecoder()
    },
    callbackRegistry(): CallbackRegistry | undefined {
        return undefined;
    }
})
