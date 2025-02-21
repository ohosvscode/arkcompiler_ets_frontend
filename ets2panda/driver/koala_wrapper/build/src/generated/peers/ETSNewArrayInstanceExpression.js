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
exports.isETSNewArrayInstanceExpression = exports.ETSNewArrayInstanceExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ETSNewArrayInstanceExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 75);
        super(pointer);
        console.warn("Warning: stub node ETSNewArrayInstanceExpression");
    }
    static createETSNewArrayInstanceExpression(typeReference, dimension) {
        return new ETSNewArrayInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._CreateETSNewArrayInstanceExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(typeReference), (0, reexport_for_generated_1.passNode)(dimension)));
    }
    static updateETSNewArrayInstanceExpression(original, typeReference, dimension) {
        return new ETSNewArrayInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateETSNewArrayInstanceExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(typeReference), (0, reexport_for_generated_1.passNode)(dimension)));
    }
    get typeReference() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSNewArrayInstanceExpressionTypeReference(reexport_for_generated_1.global.context, this.peer));
    }
    get typeReferenceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSNewArrayInstanceExpressionTypeReferenceConst(reexport_for_generated_1.global.context, this.peer));
    }
    get dimension() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSNewArrayInstanceExpressionDimension(reexport_for_generated_1.global.context, this.peer));
    }
    get dimensionConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSNewArrayInstanceExpressionDimensionConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSNewArrayInstanceExpression = ETSNewArrayInstanceExpression;
function isETSNewArrayInstanceExpression(node) {
    return node instanceof ETSNewArrayInstanceExpression;
}
exports.isETSNewArrayInstanceExpression = isETSNewArrayInstanceExpression;
if (!reexport_for_generated_1.nodeByType.has(75)) {
    reexport_for_generated_1.nodeByType.set(75, ETSNewArrayInstanceExpression);
}
//# sourceMappingURL=ETSNewArrayInstanceExpression.js.map