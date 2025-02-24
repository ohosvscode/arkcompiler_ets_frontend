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
exports.isTSIndexSignature = exports.TSIndexSignature = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypedAstNode_1 = require("./TypedAstNode");
class TSIndexSignature extends TypedAstNode_1.TypedAstNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 135);
        super(pointer);
        console.warn("Warning: stub node TSIndexSignature");
    }
    static createTSIndexSignature(param, typeAnnotation, readonly_arg) {
        return new TSIndexSignature(reexport_for_generated_1.global.generatedEs2panda._CreateTSIndexSignature(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(param), (0, reexport_for_generated_1.passNode)(typeAnnotation), readonly_arg));
    }
    static updateTSIndexSignature(original, param, typeAnnotation, readonly_arg) {
        return new TSIndexSignature(reexport_for_generated_1.global.generatedEs2panda._UpdateTSIndexSignature(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(param), (0, reexport_for_generated_1.passNode)(typeAnnotation), readonly_arg));
    }
    get paramConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSIndexSignatureParamConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSIndexSignatureTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
    get readonlyConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSIndexSignatureReadonlyConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSIndexSignature = TSIndexSignature;
function isTSIndexSignature(node) {
    return node instanceof TSIndexSignature;
}
exports.isTSIndexSignature = isTSIndexSignature;
if (!reexport_for_generated_1.nodeByType.has(135)) {
    reexport_for_generated_1.nodeByType.set(135, TSIndexSignature);
}
//# sourceMappingURL=TSIndexSignature.js.map