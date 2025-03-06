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
exports.isTSBooleanKeyword = exports.TSBooleanKeyword = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSBooleanKeyword extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 92);
        super(pointer);
        console.warn("Warning: stub node TSBooleanKeyword");
    }
    static createTSBooleanKeyword() {
        return new TSBooleanKeyword(reexport_for_generated_1.global.generatedEs2panda._CreateTSBooleanKeyword(reexport_for_generated_1.global.context));
    }
    static updateTSBooleanKeyword(original) {
        return new TSBooleanKeyword(reexport_for_generated_1.global.generatedEs2panda._UpdateTSBooleanKeyword(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.TSBooleanKeyword = TSBooleanKeyword;
function isTSBooleanKeyword(node) {
    return node instanceof TSBooleanKeyword;
}
exports.isTSBooleanKeyword = isTSBooleanKeyword;
if (!reexport_for_generated_1.nodeByType.has(92)) {
    reexport_for_generated_1.nodeByType.set(92, TSBooleanKeyword);
}
//# sourceMappingURL=TSBooleanKeyword.js.map