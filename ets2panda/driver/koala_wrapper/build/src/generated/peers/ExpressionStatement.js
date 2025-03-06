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
exports.isExpressionStatement = exports.ExpressionStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ExpressionStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 30);
        super(pointer);
        console.warn("Warning: stub node ExpressionStatement");
    }
    static createExpressionStatement(expr) {
        return new ExpressionStatement(reexport_for_generated_1.global.generatedEs2panda._CreateExpressionStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr)));
    }
    static updateExpressionStatement(original, expr) {
        return new ExpressionStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateExpressionStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr)));
    }
    get getExpressionConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ExpressionStatementGetExpressionConst(reexport_for_generated_1.global.context, this.peer));
    }
    get getExpression() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ExpressionStatementGetExpression(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ExpressionStatement = ExpressionStatement;
function isExpressionStatement(node) {
    return node instanceof ExpressionStatement;
}
exports.isExpressionStatement = isExpressionStatement;
if (!reexport_for_generated_1.nodeByType.has(30)) {
    reexport_for_generated_1.nodeByType.set(30, ExpressionStatement);
}
//# sourceMappingURL=ExpressionStatement.js.map