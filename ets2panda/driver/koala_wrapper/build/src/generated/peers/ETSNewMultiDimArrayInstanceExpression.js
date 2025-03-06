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
exports.isETSNewMultiDimArrayInstanceExpression = exports.ETSNewMultiDimArrayInstanceExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ETSNewMultiDimArrayInstanceExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 76);
        super(pointer);
        console.warn("Warning: stub node ETSNewMultiDimArrayInstanceExpression");
    }
    static createETSNewMultiDimArrayInstanceExpression(typeReference, dimensions, dimensionsLen) {
        return new ETSNewMultiDimArrayInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._CreateETSNewMultiDimArrayInstanceExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(typeReference), (0, reexport_for_generated_1.passNodeArray)(dimensions), dimensionsLen));
    }
    static updateETSNewMultiDimArrayInstanceExpression(original, typeReference, dimensions, dimensionsLen) {
        return new ETSNewMultiDimArrayInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateETSNewMultiDimArrayInstanceExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(typeReference), (0, reexport_for_generated_1.passNodeArray)(dimensions), dimensionsLen));
    }
    static create1ETSNewMultiDimArrayInstanceExpression(other) {
        return new ETSNewMultiDimArrayInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._CreateETSNewMultiDimArrayInstanceExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(other)));
    }
    static update1ETSNewMultiDimArrayInstanceExpression(original, other) {
        return new ETSNewMultiDimArrayInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateETSNewMultiDimArrayInstanceExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(other)));
    }
    get typeReference() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSNewMultiDimArrayInstanceExpressionTypeReference(reexport_for_generated_1.global.context, this.peer));
    }
    get typeReferenceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst(reexport_for_generated_1.global.context, this.peer));
    }
    get dimensions() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSNewMultiDimArrayInstanceExpressionDimensions(reexport_for_generated_1.global.context, this.peer));
    }
    get dimensionsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSNewMultiDimArrayInstanceExpressionDimensionsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSNewMultiDimArrayInstanceExpression = ETSNewMultiDimArrayInstanceExpression;
function isETSNewMultiDimArrayInstanceExpression(node) {
    return node instanceof ETSNewMultiDimArrayInstanceExpression;
}
exports.isETSNewMultiDimArrayInstanceExpression = isETSNewMultiDimArrayInstanceExpression;
if (!reexport_for_generated_1.nodeByType.has(76)) {
    reexport_for_generated_1.nodeByType.set(76, ETSNewMultiDimArrayInstanceExpression);
}
//# sourceMappingURL=ETSNewMultiDimArrayInstanceExpression.js.map