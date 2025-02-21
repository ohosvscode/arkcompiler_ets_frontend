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
exports.isChainExpression = exports.ChainExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ChainExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 12);
        super(pointer);
        console.warn("Warning: stub node ChainExpression");
    }
    static createChainExpression(expression) {
        return new ChainExpression(reexport_for_generated_1.global.generatedEs2panda._CreateChainExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expression)));
    }
    static updateChainExpression(original, expression) {
        return new ChainExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateChainExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expression)));
    }
    get getExpressionConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ChainExpressionGetExpressionConst(reexport_for_generated_1.global.context, this.peer));
    }
    get getExpression() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ChainExpressionGetExpression(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ChainExpression = ChainExpression;
function isChainExpression(node) {
    return node instanceof ChainExpression;
}
exports.isChainExpression = isChainExpression;
if (!reexport_for_generated_1.nodeByType.has(12)) {
    reexport_for_generated_1.nodeByType.set(12, ChainExpression);
}
//# sourceMappingURL=ChainExpression.js.map