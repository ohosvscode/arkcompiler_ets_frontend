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
exports.isETSNewClassInstanceExpression = exports.ETSNewClassInstanceExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ETSNewClassInstanceExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 77);
        super(pointer);
        console.warn("Warning: stub node ETSNewClassInstanceExpression");
    }
    static createETSNewClassInstanceExpression(typeReference, _arguments, argumentsLen) {
        return new ETSNewClassInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._CreateETSNewClassInstanceExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(typeReference), (0, reexport_for_generated_1.passNodeArray)(_arguments), argumentsLen));
    }
    static updateETSNewClassInstanceExpression(original, typeReference, _arguments, argumentsLen) {
        return new ETSNewClassInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateETSNewClassInstanceExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(typeReference), (0, reexport_for_generated_1.passNodeArray)(_arguments), argumentsLen));
    }
    static create1ETSNewClassInstanceExpression(other) {
        return new ETSNewClassInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._CreateETSNewClassInstanceExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(other)));
    }
    static update1ETSNewClassInstanceExpression(original, other) {
        return new ETSNewClassInstanceExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateETSNewClassInstanceExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(other)));
    }
    get getTypeRefConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSNewClassInstanceExpressionGetTypeRefConst(reexport_for_generated_1.global.context, this.peer));
    }
    get getArgumentsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSNewClassInstanceExpressionGetArgumentsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSNewClassInstanceExpression = ETSNewClassInstanceExpression;
function isETSNewClassInstanceExpression(node) {
    return node instanceof ETSNewClassInstanceExpression;
}
exports.isETSNewClassInstanceExpression = isETSNewClassInstanceExpression;
if (!reexport_for_generated_1.nodeByType.has(77)) {
    reexport_for_generated_1.nodeByType.set(77, ETSNewClassInstanceExpression);
}
//# sourceMappingURL=ETSNewClassInstanceExpression.js.map