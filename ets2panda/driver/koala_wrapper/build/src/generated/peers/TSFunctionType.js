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
exports.isTSFunctionType = exports.TSFunctionType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSFunctionType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 124);
        super(pointer);
        console.warn("Warning: stub node TSFunctionType");
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSFunctionTypeTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSFunctionTypeTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get paramsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSFunctionTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSFunctionTypeReturnTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnType() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSFunctionTypeReturnType(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSFunctionType = TSFunctionType;
function isTSFunctionType(node) {
    return node instanceof TSFunctionType;
}
exports.isTSFunctionType = isTSFunctionType;
if (!reexport_for_generated_1.nodeByType.has(124)) {
    reexport_for_generated_1.nodeByType.set(124, TSFunctionType);
}
//# sourceMappingURL=TSFunctionType.js.map