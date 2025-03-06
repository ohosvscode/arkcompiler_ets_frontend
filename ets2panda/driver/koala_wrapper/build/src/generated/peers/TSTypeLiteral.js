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
exports.isTSTypeLiteral = exports.TSTypeLiteral = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSTypeLiteral extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 103);
        super(pointer);
        console.warn("Warning: stub node TSTypeLiteral");
    }
    static createTSTypeLiteral(members, membersLen) {
        return new TSTypeLiteral(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(members), membersLen));
    }
    static updateTSTypeLiteral(original, members, membersLen) {
        return new TSTypeLiteral(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(members), membersLen));
    }
    get membersConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSTypeLiteralMembersConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSTypeLiteral = TSTypeLiteral;
function isTSTypeLiteral(node) {
    return node instanceof TSTypeLiteral;
}
exports.isTSTypeLiteral = isTSTypeLiteral;
if (!reexport_for_generated_1.nodeByType.has(103)) {
    reexport_for_generated_1.nodeByType.set(103, TSTypeLiteral);
}
//# sourceMappingURL=TSTypeLiteral.js.map