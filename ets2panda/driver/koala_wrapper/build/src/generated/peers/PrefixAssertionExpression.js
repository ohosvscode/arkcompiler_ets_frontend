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
exports.isPrefixAssertionExpression = exports.PrefixAssertionExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class PrefixAssertionExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 54);
        super(pointer);
        console.warn("Warning: stub node PrefixAssertionExpression");
    }
    static createPrefixAssertionExpression(expr, type) {
        return new PrefixAssertionExpression(reexport_for_generated_1.global.generatedEs2panda._CreatePrefixAssertionExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr), (0, reexport_for_generated_1.passNode)(type)));
    }
    static updatePrefixAssertionExpression(original, expr, type) {
        return new PrefixAssertionExpression(reexport_for_generated_1.global.generatedEs2panda._UpdatePrefixAssertionExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr), (0, reexport_for_generated_1.passNode)(type)));
    }
    get exprConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._PrefixAssertionExpressionExprConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._PrefixAssertionExpressionTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.PrefixAssertionExpression = PrefixAssertionExpression;
function isPrefixAssertionExpression(node) {
    return node instanceof PrefixAssertionExpression;
}
exports.isPrefixAssertionExpression = isPrefixAssertionExpression;
if (!reexport_for_generated_1.nodeByType.has(54)) {
    reexport_for_generated_1.nodeByType.set(54, PrefixAssertionExpression);
}
//# sourceMappingURL=PrefixAssertionExpression.js.map