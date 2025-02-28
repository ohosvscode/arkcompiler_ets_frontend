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
exports.isFunctionExpression = exports.FunctionExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class FunctionExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 35);
        super(pointer);
        console.warn("Warning: stub node FunctionExpression");
    }
    static createFunctionExpression(func) {
        return new FunctionExpression(reexport_for_generated_1.global.generatedEs2panda._CreateFunctionExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(func)));
    }
    static updateFunctionExpression(original, func) {
        return new FunctionExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateFunctionExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(func)));
    }
    static create1FunctionExpression(namedExpr, func) {
        return new FunctionExpression(reexport_for_generated_1.global.generatedEs2panda._CreateFunctionExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(namedExpr), (0, reexport_for_generated_1.passNode)(func)));
    }
    static update1FunctionExpression(original, namedExpr, func) {
        return new FunctionExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateFunctionExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(namedExpr), (0, reexport_for_generated_1.passNode)(func)));
    }
    get functionConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._FunctionExpressionFunctionConst(reexport_for_generated_1.global.context, this.peer));
    }
    get function() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._FunctionExpressionFunction(reexport_for_generated_1.global.context, this.peer));
    }
    get isAnonymousConst() {
        return reexport_for_generated_1.global.generatedEs2panda._FunctionExpressionIsAnonymousConst(reexport_for_generated_1.global.context, this.peer);
    }
    get id() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._FunctionExpressionId(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.FunctionExpression = FunctionExpression;
function isFunctionExpression(node) {
    return node instanceof FunctionExpression;
}
exports.isFunctionExpression = isFunctionExpression;
if (!reexport_for_generated_1.nodeByType.has(35)) {
    reexport_for_generated_1.nodeByType.set(35, FunctionExpression);
}
//# sourceMappingURL=FunctionExpression.js.map