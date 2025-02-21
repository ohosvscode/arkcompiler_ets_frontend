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
exports.initInterop = exports.InteropNativeModule = void 0;
const interop_1 = require("@koalaui/interop");
const path = require("path");
class InteropNativeModule {
    _StringLength(ptr) {
        throw new Error("Not implemented");
    }
    _StringData(ptr, buffer, length) {
        throw new Error("Not implemented");
    }
    _GetStringFinalizer() {
        throw new Error("Not implemented");
    }
    _InvokeFinalizer(ptr, finalizer) {
        throw new Error("Not implemented");
    }
    _GetPtrVectorSize(ptr) {
        throw new Error("Not implemented");
    }
    _GetPtrVectorElement(ptr, index) {
        throw new Error("Not implemented");
    }
}
exports.InteropNativeModule = InteropNativeModule;
function initInterop() {
    (0, interop_1.registerNativeModuleLibraryName)("InteropNativeModule", path.join(__dirname, "../native/build/es2panda"));
    const instance = new InteropNativeModule();
    (0, interop_1.loadNativeModuleLibrary)("InteropNativeModule", instance);
    return instance;
}
exports.initInterop = initInterop;
//# sourceMappingURL=InteropNativeModule.js.map