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
exports.isAwaitExpression = exports.AwaitExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class AwaitExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 4);
        super(pointer);
        console.warn("Warning: stub node AwaitExpression");
    }
    static createAwaitExpression(argument) {
        return new AwaitExpression(reexport_for_generated_1.global.generatedEs2panda._CreateAwaitExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(argument)));
    }
    static updateAwaitExpression(original, argument) {
        return new AwaitExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateAwaitExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(argument)));
    }
    get argumentConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AwaitExpressionArgumentConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.AwaitExpression = AwaitExpression;
function isAwaitExpression(node) {
    return node instanceof AwaitExpression;
}
exports.isAwaitExpression = isAwaitExpression;
if (!reexport_for_generated_1.nodeByType.has(4)) {
    reexport_for_generated_1.nodeByType.set(4, AwaitExpression);
}
//# sourceMappingURL=AwaitExpression.js.map