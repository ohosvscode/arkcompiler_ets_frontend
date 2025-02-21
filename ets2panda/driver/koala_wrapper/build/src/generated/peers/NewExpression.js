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
exports.isNewExpression = exports.NewExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class NewExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 49);
        super(pointer);
        console.warn("Warning: stub node NewExpression");
    }
    static createNewExpression(callee, _arguments, argumentsLen) {
        return new NewExpression(reexport_for_generated_1.global.generatedEs2panda._CreateNewExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(callee), (0, reexport_for_generated_1.passNodeArray)(_arguments), argumentsLen));
    }
    static updateNewExpression(original, callee, _arguments, argumentsLen) {
        return new NewExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateNewExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(callee), (0, reexport_for_generated_1.passNodeArray)(_arguments), argumentsLen));
    }
    get calleeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._NewExpressionCalleeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get argumentsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._NewExpressionArgumentsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.NewExpression = NewExpression;
function isNewExpression(node) {
    return node instanceof NewExpression;
}
exports.isNewExpression = isNewExpression;
if (!reexport_for_generated_1.nodeByType.has(49)) {
    reexport_for_generated_1.nodeByType.set(49, NewExpression);
}
//# sourceMappingURL=NewExpression.js.map