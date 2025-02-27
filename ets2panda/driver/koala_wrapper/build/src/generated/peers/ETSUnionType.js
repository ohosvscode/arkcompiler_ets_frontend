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
exports.isETSUnionType = exports.ETSUnionType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class ETSUnionType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 73);
        super(pointer);
        console.warn("Warning: stub node ETSUnionType");
    }
    static createETSUnionType(types, typesLen) {
        return new ETSUnionType(reexport_for_generated_1.global.generatedEs2panda._CreateETSUnionTypeIr(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(types), typesLen));
    }
    static updateETSUnionType(original, types, typesLen) {
        return new ETSUnionType(reexport_for_generated_1.global.generatedEs2panda._UpdateETSUnionTypeIr(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(types), typesLen));
    }
    get typesConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSUnionTypeIrTypesConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSUnionType = ETSUnionType;
function isETSUnionType(node) {
    return node instanceof ETSUnionType;
}
exports.isETSUnionType = isETSUnionType;
if (!reexport_for_generated_1.nodeByType.has(73)) {
    reexport_for_generated_1.nodeByType.set(73, ETSUnionType);
}
//# sourceMappingURL=ETSUnionType.js.map