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
exports.isTSMappedType = exports.TSMappedType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSMappedType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 113);
        super(pointer);
        console.warn("Warning: stub node TSMappedType");
    }
    static createTSMappedType(typeParameter, typeAnnotation, readonly_arg, optional_arg) {
        return new TSMappedType(reexport_for_generated_1.global.generatedEs2panda._CreateTSMappedType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(typeParameter), (0, reexport_for_generated_1.passNode)(typeAnnotation), readonly_arg, optional_arg));
    }
    static updateTSMappedType(original, typeParameter, typeAnnotation, readonly_arg, optional_arg) {
        return new TSMappedType(reexport_for_generated_1.global.generatedEs2panda._UpdateTSMappedType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(typeParameter), (0, reexport_for_generated_1.passNode)(typeAnnotation), readonly_arg, optional_arg));
    }
    get typeParameter() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSMappedTypeTypeParameter(reexport_for_generated_1.global.context, this.peer));
    }
    get typeAnnotation() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSMappedTypeTypeAnnotation(reexport_for_generated_1.global.context, this.peer));
    }
    get readonly() {
        return reexport_for_generated_1.global.generatedEs2panda._TSMappedTypeReadonly(reexport_for_generated_1.global.context, this.peer);
    }
    get optional() {
        return reexport_for_generated_1.global.generatedEs2panda._TSMappedTypeOptional(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSMappedType = TSMappedType;
function isTSMappedType(node) {
    return node instanceof TSMappedType;
}
exports.isTSMappedType = isTSMappedType;
if (!reexport_for_generated_1.nodeByType.has(113)) {
    reexport_for_generated_1.nodeByType.set(113, TSMappedType);
}
//# sourceMappingURL=TSMappedType.js.map