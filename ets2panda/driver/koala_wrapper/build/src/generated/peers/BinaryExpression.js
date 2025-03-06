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
exports.isBinaryExpression = exports.BinaryExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class BinaryExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 6);
        super(pointer);
        console.warn("Warning: stub node BinaryExpression");
    }
    static createBinaryExpression(left, right, operatorType) {
        return new BinaryExpression(reexport_for_generated_1.global.generatedEs2panda._CreateBinaryExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(left), (0, reexport_for_generated_1.passNode)(right), operatorType));
    }
    static updateBinaryExpression(original, left, right, operatorType) {
        return new BinaryExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateBinaryExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(left), (0, reexport_for_generated_1.passNode)(right), operatorType));
    }
    get leftConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionLeftConst(reexport_for_generated_1.global.context, this.peer));
    }
    get left() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionLeft(reexport_for_generated_1.global.context, this.peer));
    }
    get rightConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionRightConst(reexport_for_generated_1.global.context, this.peer));
    }
    get right() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionRight(reexport_for_generated_1.global.context, this.peer));
    }
    get resultConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionResultConst(reexport_for_generated_1.global.context, this.peer));
    }
    get result() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionResult(reexport_for_generated_1.global.context, this.peer));
    }
    get operatorTypeConst() {
        return reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionOperatorTypeConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isLogicalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionIsLogicalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isLogicalExtendedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionIsLogicalExtendedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isBitwiseConst() {
        return reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionIsBitwiseConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isArithmeticConst() {
        return reexport_for_generated_1.global.generatedEs2panda._BinaryExpressionIsArithmeticConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.BinaryExpression = BinaryExpression;
function isBinaryExpression(node) {
    return node instanceof BinaryExpression;
}
exports.isBinaryExpression = isBinaryExpression;
if (!reexport_for_generated_1.nodeByType.has(6)) {
    reexport_for_generated_1.nodeByType.set(6, BinaryExpression);
}
//# sourceMappingURL=BinaryExpression.js.map