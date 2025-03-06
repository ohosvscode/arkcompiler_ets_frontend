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
exports.isTSNamedTupleMember = exports.TSNamedTupleMember = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSNamedTupleMember extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 134);
        super(pointer);
        console.warn("Warning: stub node TSNamedTupleMember");
    }
    static createTSNamedTupleMember(label, elementType, optional_arg) {
        return new TSNamedTupleMember(reexport_for_generated_1.global.generatedEs2panda._CreateTSNamedTupleMember(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(label), (0, reexport_for_generated_1.passNode)(elementType), optional_arg));
    }
    static updateTSNamedTupleMember(original, label, elementType, optional_arg) {
        return new TSNamedTupleMember(reexport_for_generated_1.global.generatedEs2panda._UpdateTSNamedTupleMember(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(label), (0, reexport_for_generated_1.passNode)(elementType), optional_arg));
    }
    get labelConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSNamedTupleMemberLabelConst(reexport_for_generated_1.global.context, this.peer));
    }
    get elementType() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSNamedTupleMemberElementType(reexport_for_generated_1.global.context, this.peer));
    }
    get elementTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSNamedTupleMemberElementTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isOptionalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSNamedTupleMemberIsOptionalConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSNamedTupleMember = TSNamedTupleMember;
function isTSNamedTupleMember(node) {
    return node instanceof TSNamedTupleMember;
}
exports.isTSNamedTupleMember = isTSNamedTupleMember;
if (!reexport_for_generated_1.nodeByType.has(134)) {
    reexport_for_generated_1.nodeByType.set(134, TSNamedTupleMember);
}
//# sourceMappingURL=TSNamedTupleMember.js.map