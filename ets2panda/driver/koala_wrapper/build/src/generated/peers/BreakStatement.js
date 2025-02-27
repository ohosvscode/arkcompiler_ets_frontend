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
exports.isBreakStatement = exports.BreakStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class BreakStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 9);
        super(pointer);
        console.warn("Warning: stub node BreakStatement");
    }
    static createBreakStatement() {
        return new BreakStatement(reexport_for_generated_1.global.generatedEs2panda._CreateBreakStatement(reexport_for_generated_1.global.context));
    }
    static updateBreakStatement(original) {
        return new BreakStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateBreakStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
    static create1BreakStatement(ident) {
        return new BreakStatement(reexport_for_generated_1.global.generatedEs2panda._CreateBreakStatement1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(ident)));
    }
    static update1BreakStatement(original, ident) {
        return new BreakStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateBreakStatement1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(ident)));
    }
    get identConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._BreakStatementIdentConst(reexport_for_generated_1.global.context, this.peer));
    }
    get ident() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._BreakStatementIdent(reexport_for_generated_1.global.context, this.peer));
    }
    get targetConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._BreakStatementTargetConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.BreakStatement = BreakStatement;
function isBreakStatement(node) {
    return node instanceof BreakStatement;
}
exports.isBreakStatement = isBreakStatement;
if (!reexport_for_generated_1.nodeByType.has(9)) {
    reexport_for_generated_1.nodeByType.set(9, BreakStatement);
}
//# sourceMappingURL=BreakStatement.js.map