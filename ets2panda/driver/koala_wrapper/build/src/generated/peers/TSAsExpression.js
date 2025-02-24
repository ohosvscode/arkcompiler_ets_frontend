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
exports.isTSAsExpression = exports.TSAsExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const AnnotatedExpression_1 = require("./AnnotatedExpression");
class TSAsExpression extends AnnotatedExpression_1.AnnotatedExpression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 137);
        super(pointer);
        console.warn("Warning: stub node TSAsExpression");
    }
    static createTSAsExpression(expression, typeAnnotation, isConst) {
        return new TSAsExpression(reexport_for_generated_1.global.generatedEs2panda._CreateTSAsExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expression), (0, reexport_for_generated_1.passNode)(typeAnnotation), isConst));
    }
    static updateTSAsExpression(original, expression, typeAnnotation, isConst) {
        return new TSAsExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateTSAsExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expression), (0, reexport_for_generated_1.passNode)(typeAnnotation), isConst));
    }
    get exprConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSAsExpressionExprConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isConstConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSAsExpressionIsConstConst(reexport_for_generated_1.global.context, this.peer);
    }
    get typeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSAsExpressionTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSAsExpression = TSAsExpression;
function isTSAsExpression(node) {
    return node instanceof TSAsExpression;
}
exports.isTSAsExpression = isTSAsExpression;
if (!reexport_for_generated_1.nodeByType.has(137)) {
    reexport_for_generated_1.nodeByType.set(137, TSAsExpression);
}
//# sourceMappingURL=TSAsExpression.js.map