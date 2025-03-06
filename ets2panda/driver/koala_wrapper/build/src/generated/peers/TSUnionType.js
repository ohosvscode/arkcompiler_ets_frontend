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
exports.isTSUnionType = exports.TSUnionType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSUnionType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 102);
        super(pointer);
        console.warn("Warning: stub node TSUnionType");
    }
    static createTSUnionType(types, typesLen) {
        return new TSUnionType(reexport_for_generated_1.global.generatedEs2panda._CreateTSUnionType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(types), typesLen));
    }
    static updateTSUnionType(original, types, typesLen) {
        return new TSUnionType(reexport_for_generated_1.global.generatedEs2panda._UpdateTSUnionType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(types), typesLen));
    }
    get typesConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSUnionTypeTypesConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSUnionType = TSUnionType;
function isTSUnionType(node) {
    return node instanceof TSUnionType;
}
exports.isTSUnionType = isTSUnionType;
if (!reexport_for_generated_1.nodeByType.has(102)) {
    reexport_for_generated_1.nodeByType.set(102, TSUnionType);
}
//# sourceMappingURL=TSUnionType.js.map