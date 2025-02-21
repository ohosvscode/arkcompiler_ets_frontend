"use strict";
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
Object.defineProperty(exports, "__esModule", { value: true });
exports.NativePtrDecoder = void 0;
const interop_1 = require("@koalaui/interop");
const global_1 = require("../static/global");
class NativeString extends interop_1.NativeStringBase {
    constructor(ptr) {
        super(ptr);
    }
    bytesLength() {
        return global_1.global.interop._StringLength(this.ptr);
    }
    getData(data) {
        (0, interop_1.withByteArray)(data, interop_1.Access.WRITE, (dataPtr) => {
            global_1.global.interop._StringData(this.ptr, dataPtr, data.length);
        });
    }
    close() {
        global_1.global.interop._InvokeFinalizer(this.ptr, global_1.global.interop._GetStringFinalizer());
        this.ptr = interop_1.nullptr;
    }
}
(0, interop_1.providePlatformDefinedData)({
    nativeString(ptr) {
        return new NativeString(ptr);
    },
    nativeStringArrayDecoder() {
        throw new Error("Not yet implemented");
    },
    callbackRegistry() {
        return undefined;
    }
});
class NativePtrDecoder extends interop_1.ArrayDecoder {
    getArraySize(blob) {
        return global_1.global.interop._GetPtrVectorSize(blob);
    }
    disposeArray(blob) {
        // TODO
    }
    getArrayElement(blob, index) {
        return global_1.global.interop._GetPtrVectorElement(blob, index);
    }
}
exports.NativePtrDecoder = NativePtrDecoder;
//# sourceMappingURL=nativePtrDecoder.js.map