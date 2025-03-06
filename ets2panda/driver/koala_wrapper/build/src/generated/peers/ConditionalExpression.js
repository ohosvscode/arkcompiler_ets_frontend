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
exports.isConditionalExpression = exports.ConditionalExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ConditionalExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 19);
        super(pointer);
        console.warn("Warning: stub node ConditionalExpression");
    }
    static createConditionalExpression(test, consequent, alternate) {
        return new ConditionalExpression(reexport_for_generated_1.global.generatedEs2panda._CreateConditionalExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(test), (0, reexport_for_generated_1.passNode)(consequent), (0, reexport_for_generated_1.passNode)(alternate)));
    }
    static updateConditionalExpression(original, test, consequent, alternate) {
        return new ConditionalExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateConditionalExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(test), (0, reexport_for_generated_1.passNode)(consequent), (0, reexport_for_generated_1.passNode)(alternate)));
    }
    get testConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ConditionalExpressionTestConst(reexport_for_generated_1.global.context, this.peer));
    }
    get test() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ConditionalExpressionTest(reexport_for_generated_1.global.context, this.peer));
    }
    get consequentConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ConditionalExpressionConsequentConst(reexport_for_generated_1.global.context, this.peer));
    }
    get consequent() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ConditionalExpressionConsequent(reexport_for_generated_1.global.context, this.peer));
    }
    get alternateConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ConditionalExpressionAlternateConst(reexport_for_generated_1.global.context, this.peer));
    }
    get alternate() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ConditionalExpressionAlternate(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ConditionalExpression = ConditionalExpression;
function isConditionalExpression(node) {
    return node instanceof ConditionalExpression;
}
exports.isConditionalExpression = isConditionalExpression;
if (!reexport_for_generated_1.nodeByType.has(19)) {
    reexport_for_generated_1.nodeByType.set(19, ConditionalExpression);
}
//# sourceMappingURL=ConditionalExpression.js.map