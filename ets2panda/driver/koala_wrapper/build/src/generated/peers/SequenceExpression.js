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
exports.isSequenceExpression = exports.SequenceExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class SequenceExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 60);
        super(pointer);
        console.warn("Warning: stub node SequenceExpression");
    }
    static createSequenceExpression(sequence_arg, sequenceLen) {
        return new SequenceExpression(reexport_for_generated_1.global.generatedEs2panda._CreateSequenceExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(sequence_arg), sequenceLen));
    }
    static updateSequenceExpression(original, sequence_arg, sequenceLen) {
        return new SequenceExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateSequenceExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(sequence_arg), sequenceLen));
    }
    get sequenceConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._SequenceExpressionSequenceConst(reexport_for_generated_1.global.context, this.peer));
    }
    get sequence() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._SequenceExpressionSequence(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.SequenceExpression = SequenceExpression;
function isSequenceExpression(node) {
    return node instanceof SequenceExpression;
}
exports.isSequenceExpression = isSequenceExpression;
if (!reexport_for_generated_1.nodeByType.has(60)) {
    reexport_for_generated_1.nodeByType.set(60, SequenceExpression);
}
//# sourceMappingURL=SequenceExpression.js.map