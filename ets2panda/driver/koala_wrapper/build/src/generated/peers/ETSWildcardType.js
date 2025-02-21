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
exports.isETSWildcardType = exports.ETSWildcardType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class ETSWildcardType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 67);
        super(pointer);
        console.warn("Warning: stub node ETSWildcardType");
    }
    static createETSWildcardType(typeReference, flags) {
        return new ETSWildcardType(reexport_for_generated_1.global.generatedEs2panda._CreateETSWildcardType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(typeReference), flags));
    }
    static updateETSWildcardType(original, typeReference, flags) {
        return new ETSWildcardType(reexport_for_generated_1.global.generatedEs2panda._UpdateETSWildcardType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(typeReference), flags));
    }
    get typeReference() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSWildcardTypeTypeReference(reexport_for_generated_1.global.context, this.peer));
    }
    get typeReferenceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSWildcardTypeTypeReferenceConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSWildcardType = ETSWildcardType;
function isETSWildcardType(node) {
    return node instanceof ETSWildcardType;
}
exports.isETSWildcardType = isETSWildcardType;
if (!reexport_for_generated_1.nodeByType.has(67)) {
    reexport_for_generated_1.nodeByType.set(67, ETSWildcardType);
}
//# sourceMappingURL=ETSWildcardType.js.map