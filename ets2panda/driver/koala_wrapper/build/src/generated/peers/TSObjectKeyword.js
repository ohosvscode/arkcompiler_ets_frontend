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
exports.isTSObjectKeyword = exports.TSObjectKeyword = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSObjectKeyword extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 96);
        super(pointer);
        console.warn("Warning: stub node TSObjectKeyword");
    }
    static createTSObjectKeyword() {
        return new TSObjectKeyword(reexport_for_generated_1.global.generatedEs2panda._CreateTSObjectKeyword(reexport_for_generated_1.global.context));
    }
    static updateTSObjectKeyword(original) {
        return new TSObjectKeyword(reexport_for_generated_1.global.generatedEs2panda._UpdateTSObjectKeyword(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.TSObjectKeyword = TSObjectKeyword;
function isTSObjectKeyword(node) {
    return node instanceof TSObjectKeyword;
}
exports.isTSObjectKeyword = isTSObjectKeyword;
if (!reexport_for_generated_1.nodeByType.has(96)) {
    reexport_for_generated_1.nodeByType.set(96, TSObjectKeyword);
}
//# sourceMappingURL=TSObjectKeyword.js.map