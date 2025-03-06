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
exports.isReturnStatement = exports.ReturnStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ReturnStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 58);
        super(pointer);
        console.warn("Warning: stub node ReturnStatement");
    }
    static createReturnStatement() {
        return new ReturnStatement(reexport_for_generated_1.global.generatedEs2panda._CreateReturnStatement(reexport_for_generated_1.global.context));
    }
    static updateReturnStatement(original) {
        return new ReturnStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateReturnStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
    static create1ReturnStatement(argument) {
        return new ReturnStatement(reexport_for_generated_1.global.generatedEs2panda._CreateReturnStatement1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(argument)));
    }
    static update1ReturnStatement(original, argument) {
        return new ReturnStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateReturnStatement1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(argument)));
    }
    get argument() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ReturnStatementArgument(reexport_for_generated_1.global.context, this.peer));
    }
    get argumentConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ReturnStatementArgumentConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ReturnStatement = ReturnStatement;
function isReturnStatement(node) {
    return node instanceof ReturnStatement;
}
exports.isReturnStatement = isReturnStatement;
if (!reexport_for_generated_1.nodeByType.has(58)) {
    reexport_for_generated_1.nodeByType.set(58, ReturnStatement);
}
//# sourceMappingURL=ReturnStatement.js.map