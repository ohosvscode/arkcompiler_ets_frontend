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
exports.isTSConditionalType = exports.TSConditionalType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSConditionalType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 110);
        super(pointer);
        console.warn("Warning: stub node TSConditionalType");
    }
    static createTSConditionalType(checkType, extendsType, trueType, falseType) {
        return new TSConditionalType(reexport_for_generated_1.global.generatedEs2panda._CreateTSConditionalType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(checkType), (0, reexport_for_generated_1.passNode)(extendsType), (0, reexport_for_generated_1.passNode)(trueType), (0, reexport_for_generated_1.passNode)(falseType)));
    }
    static updateTSConditionalType(original, checkType, extendsType, trueType, falseType) {
        return new TSConditionalType(reexport_for_generated_1.global.generatedEs2panda._UpdateTSConditionalType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(checkType), (0, reexport_for_generated_1.passNode)(extendsType), (0, reexport_for_generated_1.passNode)(trueType), (0, reexport_for_generated_1.passNode)(falseType)));
    }
    get checkTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSConditionalTypeCheckTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get extendsTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSConditionalTypeExtendsTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get trueTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSConditionalTypeTrueTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get falseTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSConditionalTypeFalseTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSConditionalType = TSConditionalType;
function isTSConditionalType(node) {
    return node instanceof TSConditionalType;
}
exports.isTSConditionalType = isTSConditionalType;
if (!reexport_for_generated_1.nodeByType.has(110)) {
    reexport_for_generated_1.nodeByType.set(110, TSConditionalType);
}
//# sourceMappingURL=TSConditionalType.js.map