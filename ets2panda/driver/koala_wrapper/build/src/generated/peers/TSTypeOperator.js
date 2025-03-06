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
exports.isTSTypeOperator = exports.TSTypeOperator = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSTypeOperator extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 116);
        super(pointer);
        console.warn("Warning: stub node TSTypeOperator");
    }
    static createTSTypeOperator(type, operatorType) {
        return new TSTypeOperator(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeOperator(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(type), operatorType));
    }
    static updateTSTypeOperator(original, type, operatorType) {
        return new TSTypeOperator(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeOperator(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(type), operatorType));
    }
    get typeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeOperatorTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isReadonlyConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSTypeOperatorIsReadonlyConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isKeyofConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSTypeOperatorIsKeyofConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isUniqueConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSTypeOperatorIsUniqueConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSTypeOperator = TSTypeOperator;
function isTSTypeOperator(node) {
    return node instanceof TSTypeOperator;
}
exports.isTSTypeOperator = isTSTypeOperator;
if (!reexport_for_generated_1.nodeByType.has(116)) {
    reexport_for_generated_1.nodeByType.set(116, TSTypeOperator);
}
//# sourceMappingURL=TSTypeOperator.js.map