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
exports.isETSFunctionType = exports.ETSFunctionType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class ETSFunctionType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 66);
        super(pointer);
        console.warn("Warning: stub node ETSFunctionType");
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get paramsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrReturnTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnType() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrReturnType(reexport_for_generated_1.global.context, this.peer));
    }
    get functionalInterface() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrFunctionalInterface(reexport_for_generated_1.global.context, this.peer));
    }
    get functionalInterfaceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrFunctionalInterfaceConst(reexport_for_generated_1.global.context, this.peer));
    }
    get flags() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrFlags(reexport_for_generated_1.global.context, this.peer);
    }
    get isThrowingConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrIsThrowingConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isRethrowingConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrIsRethrowingConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isExtensionFunctionConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSFunctionTypeIrIsExtensionFunctionConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.ETSFunctionType = ETSFunctionType;
function isETSFunctionType(node) {
    return node instanceof ETSFunctionType;
}
exports.isETSFunctionType = isETSFunctionType;
if (!reexport_for_generated_1.nodeByType.has(66)) {
    reexport_for_generated_1.nodeByType.set(66, ETSFunctionType);
}
//# sourceMappingURL=ETSFunctionType.js.map