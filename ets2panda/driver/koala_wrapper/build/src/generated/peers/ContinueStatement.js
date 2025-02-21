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
exports.isContinueStatement = exports.ContinueStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ContinueStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 20);
        super(pointer);
        console.warn("Warning: stub node ContinueStatement");
    }
    static createContinueStatement() {
        return new ContinueStatement(reexport_for_generated_1.global.generatedEs2panda._CreateContinueStatement(reexport_for_generated_1.global.context));
    }
    static updateContinueStatement(original) {
        return new ContinueStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateContinueStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
    static create1ContinueStatement(ident) {
        return new ContinueStatement(reexport_for_generated_1.global.generatedEs2panda._CreateContinueStatement1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(ident)));
    }
    static update1ContinueStatement(original, ident) {
        return new ContinueStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateContinueStatement1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(ident)));
    }
    get identConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ContinueStatementIdentConst(reexport_for_generated_1.global.context, this.peer));
    }
    get ident() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ContinueStatementIdent(reexport_for_generated_1.global.context, this.peer));
    }
    get targetConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ContinueStatementTargetConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ContinueStatement = ContinueStatement;
function isContinueStatement(node) {
    return node instanceof ContinueStatement;
}
exports.isContinueStatement = isContinueStatement;
if (!reexport_for_generated_1.nodeByType.has(20)) {
    reexport_for_generated_1.nodeByType.set(20, ContinueStatement);
}
//# sourceMappingURL=ContinueStatement.js.map