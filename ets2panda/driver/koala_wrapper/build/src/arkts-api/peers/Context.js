"use strict";
/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
exports.Context = void 0;
const ArktsObject_1 = require("./ArktsObject");
const global_1 = require("../static/global");
const utils_1 = require("../../utils");
const private_1 = require("../utilities/private");
const utils_2 = require("../../utils");
class Context extends ArktsObject_1.ArktsObject {
    constructor(peer) {
        super(peer);
    }
    static createFromString(source) {
        if (!global_1.global.configIsInitialized()) {
            (0, utils_1.throwError)(`Config not initialized`);
        }
        return new Context(global_1.global.es2panda._CreateContextFromString(global_1.global.config, (0, private_1.passString)(source), (0, private_1.passString)(global_1.global.filePath)));
    }
    static destroyAndRecreate(ast) {
        const source = (0, utils_2.filterSource)(ast.dumpSrc());
        global_1.global.es2panda._DestroyContext(global_1.global.context);
        global_1.global.context = Context.createFromString(source).peer;
        return new Context(global_1.global.context);
    }
}
exports.Context = Context;
//# sourceMappingURL=Context.js.map