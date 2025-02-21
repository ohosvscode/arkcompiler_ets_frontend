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
exports.isTSSignatureDeclaration = exports.TSSignatureDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypedAstNode_1 = require("./TypedAstNode");
class TSSignatureDeclaration extends TypedAstNode_1.TypedAstNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 106);
        super(pointer);
        console.warn("Warning: stub node TSSignatureDeclaration");
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSSignatureDeclarationTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSSignatureDeclarationTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get paramsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSSignatureDeclarationParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnTypeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSSignatureDeclarationReturnTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnTypeAnnotation() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSSignatureDeclarationReturnTypeAnnotation(reexport_for_generated_1.global.context, this.peer));
    }
    get kindConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSSignatureDeclarationKindConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSSignatureDeclaration = TSSignatureDeclaration;
function isTSSignatureDeclaration(node) {
    return node instanceof TSSignatureDeclaration;
}
exports.isTSSignatureDeclaration = isTSSignatureDeclaration;
if (!reexport_for_generated_1.nodeByType.has(106)) {
    reexport_for_generated_1.nodeByType.set(106, TSSignatureDeclaration);
}
//# sourceMappingURL=TSSignatureDeclaration.js.map