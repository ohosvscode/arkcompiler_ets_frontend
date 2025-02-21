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
exports.isTSTypeReference = exports.TSTypeReference = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSTypeReference extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 127);
        super(pointer);
        console.warn("Warning: stub node TSTypeReference");
    }
    static createTSTypeReference(typeName, typeParams) {
        return new TSTypeReference(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeReference(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(typeName), (0, reexport_for_generated_1.passNode)(typeParams)));
    }
    static updateTSTypeReference(original, typeName, typeParams) {
        return new TSTypeReference(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeReference(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(typeName), (0, reexport_for_generated_1.passNode)(typeParams)));
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeReferenceTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeNameConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeReferenceTypeNameConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSTypeReference = TSTypeReference;
function isTSTypeReference(node) {
    return node instanceof TSTypeReference;
}
exports.isTSTypeReference = isTSTypeReference;
if (!reexport_for_generated_1.nodeByType.has(127)) {
    reexport_for_generated_1.nodeByType.set(127, TSTypeReference);
}
//# sourceMappingURL=TSTypeReference.js.map