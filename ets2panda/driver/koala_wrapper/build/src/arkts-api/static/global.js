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
exports.global = void 0;
const utils_1 = require("../../utils");
const Es2pandaNativeModule_1 = require("../../Es2pandaNativeModule");
const InteropNativeModule_1 = require("../../InteropNativeModule");
class global {
    static set config(config) {
        if (global._config !== undefined) {
            (0, utils_1.throwError)('Global.config already initialized');
        }
        global._config = config;
    }
    static get config() {
        var _a;
        return (_a = global._config) !== null && _a !== void 0 ? _a : (0, utils_1.throwError)('Global.config not initialized');
    }
    static configIsInitialized() {
        return global._config !== undefined;
    }
    static set context(context) {
        global._context = context;
    }
    static get context() {
        var _a;
        return (_a = global._context) !== null && _a !== void 0 ? _a : (0, utils_1.throwError)('Global.context not initialized');
    }
    static get es2panda() {
        if (this._es2panda === undefined) {
            this._es2panda = (0, Es2pandaNativeModule_1.initEs2panda)();
        }
        return this._es2panda;
    }
    static get generatedEs2panda() {
        if (this._generatedEs2panda === undefined) {
            this._generatedEs2panda = (0, Es2pandaNativeModule_1.initGeneratedEs2panda)();
        }
        return this._generatedEs2panda;
    }
    static get interop() {
        if (this._interop === undefined)
            this._interop = (0, InteropNativeModule_1.initInterop)();
        return this._interop;
    }
    static resetConfig() {
        global._config = undefined;
    }
}
exports.global = global;
global.filePath = "./plugins/input/main.sts";
global._es2panda = undefined;
global._generatedEs2panda = undefined;
global._interop = undefined;
//# sourceMappingURL=global.js.map