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
exports.isUnaryExpression = exports.UnaryExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class UnaryExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 147);
        super(pointer);
        console.warn("Warning: stub node UnaryExpression");
    }
    static createUnaryExpression(argument, unaryOperator) {
        return new UnaryExpression(reexport_for_generated_1.global.generatedEs2panda._CreateUnaryExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(argument), unaryOperator));
    }
    static updateUnaryExpression(original, argument, unaryOperator) {
        return new UnaryExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateUnaryExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(argument), unaryOperator));
    }
    get operatorTypeConst() {
        return reexport_for_generated_1.global.generatedEs2panda._UnaryExpressionOperatorTypeConst(reexport_for_generated_1.global.context, this.peer);
    }
    get argument() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._UnaryExpressionArgument(reexport_for_generated_1.global.context, this.peer));
    }
    get argumentConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._UnaryExpressionArgumentConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.UnaryExpression = UnaryExpression;
function isUnaryExpression(node) {
    return node instanceof UnaryExpression;
}
exports.isUnaryExpression = isUnaryExpression;
if (!reexport_for_generated_1.nodeByType.has(147)) {
    reexport_for_generated_1.nodeByType.set(147, UnaryExpression);
}
//# sourceMappingURL=UnaryExpression.js.map