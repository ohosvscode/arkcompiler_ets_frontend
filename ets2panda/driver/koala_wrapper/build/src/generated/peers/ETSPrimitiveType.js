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
exports.isETSPrimitiveType = exports.ETSPrimitiveType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class ETSPrimitiveType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 68);
        super(pointer);
        console.warn("Warning: stub node ETSPrimitiveType");
    }
    static createETSPrimitiveType(type) {
        return new ETSPrimitiveType(reexport_for_generated_1.global.generatedEs2panda._CreateETSPrimitiveType(reexport_for_generated_1.global.context, type));
    }
    static updateETSPrimitiveType(original, type) {
        return new ETSPrimitiveType(reexport_for_generated_1.global.generatedEs2panda._UpdateETSPrimitiveType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), type));
    }
    get getPrimitiveTypeConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSPrimitiveTypeGetPrimitiveTypeConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.ETSPrimitiveType = ETSPrimitiveType;
function isETSPrimitiveType(node) {
    return node instanceof ETSPrimitiveType;
}
exports.isETSPrimitiveType = isETSPrimitiveType;
if (!reexport_for_generated_1.nodeByType.has(68)) {
    reexport_for_generated_1.nodeByType.set(68, ETSPrimitiveType);
}
//# sourceMappingURL=ETSPrimitiveType.js.map