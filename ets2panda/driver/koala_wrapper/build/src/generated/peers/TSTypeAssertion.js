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
exports.isTSTypeAssertion = exports.TSTypeAssertion = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const AnnotatedExpression_1 = require("./AnnotatedExpression");
class TSTypeAssertion extends AnnotatedExpression_1.AnnotatedExpression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 139);
        super(pointer);
        console.warn("Warning: stub node TSTypeAssertion");
    }
    static createTSTypeAssertion(typeAnnotation, expression) {
        return new TSTypeAssertion(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeAssertion(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(typeAnnotation), (0, reexport_for_generated_1.passNode)(expression)));
    }
    static updateTSTypeAssertion(original, typeAnnotation, expression) {
        return new TSTypeAssertion(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeAssertion(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(typeAnnotation), (0, reexport_for_generated_1.passNode)(expression)));
    }
    get getExpressionConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeAssertionGetExpressionConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeAssertionTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSTypeAssertion = TSTypeAssertion;
function isTSTypeAssertion(node) {
    return node instanceof TSTypeAssertion;
}
exports.isTSTypeAssertion = isTSTypeAssertion;
if (!reexport_for_generated_1.nodeByType.has(139)) {
    reexport_for_generated_1.nodeByType.set(139, TSTypeAssertion);
}
//# sourceMappingURL=TSTypeAssertion.js.map