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
exports.isUpdateExpression = exports.UpdateExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class UpdateExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 148);
        super(pointer);
        console.warn("Warning: stub node UpdateExpression");
    }
    static createUpdateExpression(argument, updateOperator, isPrefix) {
        return new UpdateExpression(reexport_for_generated_1.global.generatedEs2panda._CreateUpdateExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(argument), updateOperator, isPrefix));
    }
    static updateUpdateExpression(original, argument, updateOperator, isPrefix) {
        return new UpdateExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateUpdateExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(argument), updateOperator, isPrefix));
    }
    get operatorTypeConst() {
        return reexport_for_generated_1.global.generatedEs2panda._UpdateExpressionOperatorTypeConst(reexport_for_generated_1.global.context, this.peer);
    }
    get argument() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._UpdateExpressionArgument(reexport_for_generated_1.global.context, this.peer));
    }
    get argumentConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._UpdateExpressionArgumentConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isPrefixConst() {
        return reexport_for_generated_1.global.generatedEs2panda._UpdateExpressionIsPrefixConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.UpdateExpression = UpdateExpression;
function isUpdateExpression(node) {
    return node instanceof UpdateExpression;
}
exports.isUpdateExpression = isUpdateExpression;
if (!reexport_for_generated_1.nodeByType.has(148)) {
    reexport_for_generated_1.nodeByType.set(148, UpdateExpression);
}
//# sourceMappingURL=UpdateExpression.js.map