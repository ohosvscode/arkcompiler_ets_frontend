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
exports.isTSTupleType = exports.TSTupleType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSTupleType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 133);
        super(pointer);
        console.warn("Warning: stub node TSTupleType");
    }
    static createTSTupleType(elementTypes, elementTypesLen) {
        return new TSTupleType(reexport_for_generated_1.global.generatedEs2panda._CreateTSTupleType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(elementTypes), elementTypesLen));
    }
    static updateTSTupleType(original, elementTypes, elementTypesLen) {
        return new TSTupleType(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTupleType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(elementTypes), elementTypesLen));
    }
    get elementTypeConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSTupleTypeElementTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSTupleType = TSTupleType;
function isTSTupleType(node) {
    return node instanceof TSTupleType;
}
exports.isTSTupleType = isTSTupleType;
if (!reexport_for_generated_1.nodeByType.has(133)) {
    reexport_for_generated_1.nodeByType.set(133, TSTupleType);
}
//# sourceMappingURL=TSTupleType.js.map