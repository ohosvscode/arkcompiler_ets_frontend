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
exports.isTSMethodSignature = exports.TSMethodSignature = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
class TSMethodSignature extends reexport_for_generated_1.AstNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 105);
        super(pointer);
        console.warn("Warning: stub node TSMethodSignature");
    }
    get keyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSMethodSignatureKeyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get key() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSMethodSignatureKey(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSMethodSignatureTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSMethodSignatureTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get paramsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSMethodSignatureParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnTypeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSMethodSignatureReturnTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnTypeAnnotation() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSMethodSignatureReturnTypeAnnotation(reexport_for_generated_1.global.context, this.peer));
    }
    get computedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSMethodSignatureComputedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get optionalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSMethodSignatureOptionalConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSMethodSignature = TSMethodSignature;
function isTSMethodSignature(node) {
    return node instanceof TSMethodSignature;
}
exports.isTSMethodSignature = isTSMethodSignature;
if (!reexport_for_generated_1.nodeByType.has(105)) {
    reexport_for_generated_1.nodeByType.set(105, TSMethodSignature);
}
//# sourceMappingURL=TSMethodSignature.js.map