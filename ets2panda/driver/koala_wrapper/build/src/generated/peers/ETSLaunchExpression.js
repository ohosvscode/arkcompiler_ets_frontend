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
exports.isETSLaunchExpression = exports.ETSLaunchExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ETSLaunchExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 74);
        super(pointer);
        console.warn("Warning: stub node ETSLaunchExpression");
    }
    static createETSLaunchExpression(expr) {
        return new ETSLaunchExpression(reexport_for_generated_1.global.generatedEs2panda._CreateETSLaunchExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr)));
    }
    static updateETSLaunchExpression(original, expr) {
        return new ETSLaunchExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateETSLaunchExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr)));
    }
    get callConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSLaunchExpressionCallConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSLaunchExpression = ETSLaunchExpression;
function isETSLaunchExpression(node) {
    return node instanceof ETSLaunchExpression;
}
exports.isETSLaunchExpression = isETSLaunchExpression;
if (!reexport_for_generated_1.nodeByType.has(74)) {
    reexport_for_generated_1.nodeByType.set(74, ETSLaunchExpression);
}
//# sourceMappingURL=ETSLaunchExpression.js.map