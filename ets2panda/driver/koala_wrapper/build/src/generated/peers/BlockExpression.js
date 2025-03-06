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
exports.isBlockExpression = exports.BlockExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class BlockExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 154);
        super(pointer);
        console.warn("Warning: stub node BlockExpression");
    }
    get statementsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._BlockExpressionStatementsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get statements() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._BlockExpressionStatements(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.BlockExpression = BlockExpression;
function isBlockExpression(node) {
    return node instanceof BlockExpression;
}
exports.isBlockExpression = isBlockExpression;
if (!reexport_for_generated_1.nodeByType.has(154)) {
    reexport_for_generated_1.nodeByType.set(154, BlockExpression);
}
//# sourceMappingURL=BlockExpression.js.map