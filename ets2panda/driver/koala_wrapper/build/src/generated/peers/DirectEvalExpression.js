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
exports.isDirectEvalExpression = exports.DirectEvalExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const CallExpression_1 = require("./CallExpression");
class DirectEvalExpression extends CallExpression_1.CallExpression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 23);
        super(pointer);
        console.warn("Warning: stub node DirectEvalExpression");
    }
    static createDirectEvalExpression(callee, _arguments, argumentsLen, typeParams, optional_arg, parserStatus) {
        return new DirectEvalExpression(reexport_for_generated_1.global.generatedEs2panda._CreateDirectEvalExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(callee), (0, reexport_for_generated_1.passNodeArray)(_arguments), argumentsLen, (0, reexport_for_generated_1.passNode)(typeParams), optional_arg, parserStatus));
    }
    static updateDirectEvalExpression(original, callee, _arguments, argumentsLen, typeParams, optional_arg, parserStatus) {
        return new DirectEvalExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateDirectEvalExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(callee), (0, reexport_for_generated_1.passNodeArray)(_arguments), argumentsLen, (0, reexport_for_generated_1.passNode)(typeParams), optional_arg, parserStatus));
    }
}
exports.DirectEvalExpression = DirectEvalExpression;
function isDirectEvalExpression(node) {
    return node instanceof DirectEvalExpression;
}
exports.isDirectEvalExpression = isDirectEvalExpression;
if (!reexport_for_generated_1.nodeByType.has(23)) {
    reexport_for_generated_1.nodeByType.set(23, DirectEvalExpression);
}
//# sourceMappingURL=DirectEvalExpression.js.map