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
exports.isTSIndexedAccessType = exports.TSIndexedAccessType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSIndexedAccessType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 129);
        super(pointer);
        console.warn("Warning: stub node TSIndexedAccessType");
    }
    static createTSIndexedAccessType(objectType, indexType) {
        return new TSIndexedAccessType(reexport_for_generated_1.global.generatedEs2panda._CreateTSIndexedAccessType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(objectType), (0, reexport_for_generated_1.passNode)(indexType)));
    }
    static updateTSIndexedAccessType(original, objectType, indexType) {
        return new TSIndexedAccessType(reexport_for_generated_1.global.generatedEs2panda._UpdateTSIndexedAccessType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(objectType), (0, reexport_for_generated_1.passNode)(indexType)));
    }
    get objectTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSIndexedAccessTypeObjectTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get indexTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSIndexedAccessTypeIndexTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSIndexedAccessType = TSIndexedAccessType;
function isTSIndexedAccessType(node) {
    return node instanceof TSIndexedAccessType;
}
exports.isTSIndexedAccessType = isTSIndexedAccessType;
if (!reexport_for_generated_1.nodeByType.has(129)) {
    reexport_for_generated_1.nodeByType.set(129, TSIndexedAccessType);
}
//# sourceMappingURL=TSIndexedAccessType.js.map