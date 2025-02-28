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
exports.Config = void 0;
const ArktsObject_1 = require("./ArktsObject");
const global_1 = require("../static/global");
const private_1 = require("../utilities/private");
class Config extends ArktsObject_1.ArktsObject {
    constructor(peer) {
        super(peer);
        // TODO: wait for getter from api
        this.path = ``;
    }
    static create(input) {
        console.log("Keeeeeee Config: create global.es2panda._CreateConfig");
        return new Config(global_1.global.es2panda._CreateConfig(input.length, (0, private_1.passStringArray)(input)));
    }
    static createDefault() {
        if (global_1.global.configIsInitialized()) {
            console.warn(`Config already initialized`);
            return new Config(global_1.global.config);
        }
        return new Config(global_1.global.es2panda._CreateConfig(4, (0, private_1.passStringArray)(["", "--arktsconfig", "./arktsconfig.json", global_1.global.filePath])));
    }
}
exports.Config = Config;
//# sourceMappingURL=Config.js.map