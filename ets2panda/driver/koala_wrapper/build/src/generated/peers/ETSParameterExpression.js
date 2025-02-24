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
exports.isETSParameterExpression = exports.ETSParameterExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ETSParameterExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 79);
        super(pointer);
        console.warn("Warning: stub node ETSParameterExpression");
    }
    static createETSParameterExpression(identOrSpread, initializer) {
        return new ETSParameterExpression(reexport_for_generated_1.global.generatedEs2panda._CreateETSParameterExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(identOrSpread), (0, reexport_for_generated_1.passNode)(initializer)));
    }
    static updateETSParameterExpression(original, identOrSpread, initializer) {
        return new ETSParameterExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateETSParameterExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(identOrSpread), (0, reexport_for_generated_1.passNode)(initializer)));
    }
    get isDefaultConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSParameterExpressionIsDefaultConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isRestParameterConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSParameterExpressionIsRestParameterConst(reexport_for_generated_1.global.context, this.peer);
    }
    get getRequiredParamsConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSParameterExpressionGetRequiredParamsConst(reexport_for_generated_1.global.context, this.peer);
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSParameterExpressionAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSParameterExpressionAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSParameterExpression = ETSParameterExpression;
function isETSParameterExpression(node) {
    return node instanceof ETSParameterExpression;
}
exports.isETSParameterExpression = isETSParameterExpression;
if (!reexport_for_generated_1.nodeByType.has(79)) {
    reexport_for_generated_1.nodeByType.set(79, ETSParameterExpression);
}
//# sourceMappingURL=ETSParameterExpression.js.map