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
exports.isETSTypeReferencePart = exports.ETSTypeReferencePart = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class ETSTypeReferencePart extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 72);
        super(pointer);
        console.warn("Warning: stub node ETSTypeReferencePart");
    }
    static createETSTypeReferencePart(name, typeParams, prev) {
        return new ETSTypeReferencePart(reexport_for_generated_1.global.generatedEs2panda._CreateETSTypeReferencePart(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(name), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(prev)));
    }
    static updateETSTypeReferencePart(original, name, typeParams, prev) {
        return new ETSTypeReferencePart(reexport_for_generated_1.global.generatedEs2panda._UpdateETSTypeReferencePart(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(name), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(prev)));
    }
    static create1ETSTypeReferencePart(name) {
        return new ETSTypeReferencePart(reexport_for_generated_1.global.generatedEs2panda._CreateETSTypeReferencePart1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(name)));
    }
    static update1ETSTypeReferencePart(original, name) {
        return new ETSTypeReferencePart(reexport_for_generated_1.global.generatedEs2panda._UpdateETSTypeReferencePart1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(name)));
    }
    get previous() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSTypeReferencePartPrevious(reexport_for_generated_1.global.context, this.peer));
    }
    get previousConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSTypeReferencePartPreviousConst(reexport_for_generated_1.global.context, this.peer));
    }
    get name() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSTypeReferencePartName(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSTypeReferencePartTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get nameConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSTypeReferencePartNameConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSTypeReferencePart = ETSTypeReferencePart;
function isETSTypeReferencePart(node) {
    return node instanceof ETSTypeReferencePart;
}
exports.isETSTypeReferencePart = isETSTypeReferencePart;
if (!reexport_for_generated_1.nodeByType.has(72)) {
    reexport_for_generated_1.nodeByType.set(72, ETSTypeReferencePart);
}
//# sourceMappingURL=ETSTypeReferencePart.js.map