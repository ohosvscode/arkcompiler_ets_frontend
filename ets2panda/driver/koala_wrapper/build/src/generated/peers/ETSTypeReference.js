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
exports.isETSTypeReference = exports.ETSTypeReference = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class ETSTypeReference extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 71);
        super(pointer);
        console.warn("Warning: stub node ETSTypeReference");
    }
    static createETSTypeReference(part) {
        return new ETSTypeReference(reexport_for_generated_1.global.generatedEs2panda._CreateETSTypeReference(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(part)));
    }
    static updateETSTypeReference(original, part) {
        return new ETSTypeReference(reexport_for_generated_1.global.generatedEs2panda._UpdateETSTypeReference(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(part)));
    }
    get part() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSTypeReferencePart(reexport_for_generated_1.global.context, this.peer));
    }
    get partConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSTypeReferencePartConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSTypeReference = ETSTypeReference;
function isETSTypeReference(node) {
    return node instanceof ETSTypeReference;
}
exports.isETSTypeReference = isETSTypeReference;
if (!reexport_for_generated_1.nodeByType.has(71)) {
    reexport_for_generated_1.nodeByType.set(71, ETSTypeReference);
}
//# sourceMappingURL=ETSTypeReference.js.map