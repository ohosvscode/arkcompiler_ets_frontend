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
exports.isTSNonNullExpression = exports.TSNonNullExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TSNonNullExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 99);
        super(pointer);
        console.warn("Warning: stub node TSNonNullExpression");
    }
    static createTSNonNullExpression(expr) {
        return new TSNonNullExpression(reexport_for_generated_1.global.generatedEs2panda._CreateTSNonNullExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr)));
    }
    static updateTSNonNullExpression(original, expr) {
        return new TSNonNullExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateTSNonNullExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr)));
    }
    get exprConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSNonNullExpressionExprConst(reexport_for_generated_1.global.context, this.peer));
    }
    get expr() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSNonNullExpressionExpr(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSNonNullExpression = TSNonNullExpression;
function isTSNonNullExpression(node) {
    return node instanceof TSNonNullExpression;
}
exports.isTSNonNullExpression = isTSNonNullExpression;
if (!reexport_for_generated_1.nodeByType.has(99)) {
    reexport_for_generated_1.nodeByType.set(99, TSNonNullExpression);
}
//# sourceMappingURL=TSNonNullExpression.js.map