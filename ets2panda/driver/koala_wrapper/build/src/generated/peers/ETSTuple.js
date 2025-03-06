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
exports.isETSTuple = exports.ETSTuple = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class ETSTuple extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 80);
        super(pointer);
        console.warn("Warning: stub node ETSTuple");
    }
    static createETSTuple() {
        return new ETSTuple(reexport_for_generated_1.global.generatedEs2panda._CreateETSTuple(reexport_for_generated_1.global.context));
    }
    static updateETSTuple(original) {
        return new ETSTuple(reexport_for_generated_1.global.generatedEs2panda._UpdateETSTuple(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
    static create1ETSTuple(size) {
        return new ETSTuple(reexport_for_generated_1.global.generatedEs2panda._CreateETSTuple1(reexport_for_generated_1.global.context, size));
    }
    static update1ETSTuple(original, size) {
        return new ETSTuple(reexport_for_generated_1.global.generatedEs2panda._UpdateETSTuple1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), size));
    }
    static create2ETSTuple(typeList, typeListLen) {
        return new ETSTuple(reexport_for_generated_1.global.generatedEs2panda._CreateETSTuple2(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(typeList), typeListLen));
    }
    static update2ETSTuple(original, typeList, typeListLen) {
        return new ETSTuple(reexport_for_generated_1.global.generatedEs2panda._UpdateETSTuple2(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(typeList), typeListLen));
    }
    get getTupleSizeConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSTupleGetTupleSizeConst(reexport_for_generated_1.global.context, this.peer);
    }
    get getTupleTypeAnnotationsListConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSTupleGetTupleTypeAnnotationsListConst(reexport_for_generated_1.global.context, this.peer));
    }
    get hasSpreadTypeConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSTupleHasSpreadTypeConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.ETSTuple = ETSTuple;
function isETSTuple(node) {
    return node instanceof ETSTuple;
}
exports.isETSTuple = isETSTuple;
if (!reexport_for_generated_1.nodeByType.has(80)) {
    reexport_for_generated_1.nodeByType.set(80, ETSTuple);
}
//# sourceMappingURL=ETSTuple.js.map