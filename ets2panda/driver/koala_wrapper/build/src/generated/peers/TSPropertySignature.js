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
exports.isTSPropertySignature = exports.TSPropertySignature = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const AnnotatedAstNode_1 = require("./AnnotatedAstNode");
class TSPropertySignature extends AnnotatedAstNode_1.AnnotatedAstNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 104);
        super(pointer);
        console.warn("Warning: stub node TSPropertySignature");
    }
    static createTSPropertySignature(key, typeAnnotation, computed, optional_arg, readonly_arg) {
        return new TSPropertySignature(reexport_for_generated_1.global.generatedEs2panda._CreateTSPropertySignature(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(typeAnnotation), computed, optional_arg, readonly_arg));
    }
    static updateTSPropertySignature(original, key, typeAnnotation, computed, optional_arg, readonly_arg) {
        return new TSPropertySignature(reexport_for_generated_1.global.generatedEs2panda._UpdateTSPropertySignature(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(typeAnnotation), computed, optional_arg, readonly_arg));
    }
    get keyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSPropertySignatureKeyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get key() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSPropertySignatureKey(reexport_for_generated_1.global.context, this.peer));
    }
    get computedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSPropertySignatureComputedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get optionalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSPropertySignatureOptionalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get readonlyConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSPropertySignatureReadonlyConst(reexport_for_generated_1.global.context, this.peer);
    }
    get typeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSPropertySignatureTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSPropertySignature = TSPropertySignature;
function isTSPropertySignature(node) {
    return node instanceof TSPropertySignature;
}
exports.isTSPropertySignature = isTSPropertySignature;
if (!reexport_for_generated_1.nodeByType.has(104)) {
    reexport_for_generated_1.nodeByType.set(104, TSPropertySignature);
}
//# sourceMappingURL=TSPropertySignature.js.map