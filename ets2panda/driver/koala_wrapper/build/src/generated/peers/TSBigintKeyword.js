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
exports.isTSBigintKeyword = exports.TSBigintKeyword = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSBigintKeyword extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 97);
        super(pointer);
        console.warn("Warning: stub node TSBigintKeyword");
    }
    static createTSBigintKeyword() {
        return new TSBigintKeyword(reexport_for_generated_1.global.generatedEs2panda._CreateTSBigintKeyword(reexport_for_generated_1.global.context));
    }
    static updateTSBigintKeyword(original) {
        return new TSBigintKeyword(reexport_for_generated_1.global.generatedEs2panda._UpdateTSBigintKeyword(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.TSBigintKeyword = TSBigintKeyword;
function isTSBigintKeyword(node) {
    return node instanceof TSBigintKeyword;
}
exports.isTSBigintKeyword = isTSBigintKeyword;
if (!reexport_for_generated_1.nodeByType.has(97)) {
    reexport_for_generated_1.nodeByType.set(97, TSBigintKeyword);
}
//# sourceMappingURL=TSBigintKeyword.js.map