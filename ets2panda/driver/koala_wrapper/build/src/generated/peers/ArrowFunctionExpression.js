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
exports.isArrowFunctionExpression = exports.ArrowFunctionExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ArrowFunctionExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 0);
        super(pointer);
        console.warn("Warning: stub node ArrowFunctionExpression");
    }
    static createArrowFunctionExpression(func) {
        return new ArrowFunctionExpression(reexport_for_generated_1.global.generatedEs2panda._CreateArrowFunctionExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(func)));
    }
    static updateArrowFunctionExpression(original, func) {
        return new ArrowFunctionExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateArrowFunctionExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(func)));
    }
    static create1ArrowFunctionExpression(other) {
        return new ArrowFunctionExpression(reexport_for_generated_1.global.generatedEs2panda._CreateArrowFunctionExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(other)));
    }
    static update1ArrowFunctionExpression(original, other) {
        return new ArrowFunctionExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateArrowFunctionExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(other)));
    }
    get functionConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ArrowFunctionExpressionFunctionConst(reexport_for_generated_1.global.context, this.peer));
    }
    get function() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ArrowFunctionExpressionFunction(reexport_for_generated_1.global.context, this.peer));
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ArrowFunctionExpressionAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ArrowFunctionExpressionAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ArrowFunctionExpression = ArrowFunctionExpression;
function isArrowFunctionExpression(node) {
    return node instanceof ArrowFunctionExpression;
}
exports.isArrowFunctionExpression = isArrowFunctionExpression;
if (!reexport_for_generated_1.nodeByType.has(0)) {
    reexport_for_generated_1.nodeByType.set(0, ArrowFunctionExpression);
}
//# sourceMappingURL=ArrowFunctionExpression.js.map