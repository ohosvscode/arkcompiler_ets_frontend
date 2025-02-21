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
exports.isTryStatement = exports.TryStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class TryStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 146);
        super(pointer);
        console.warn("Warning: stub node TryStatement");
    }
    get finallyBlockConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TryStatementFinallyBlockConst(reexport_for_generated_1.global.context, this.peer));
    }
    get blockConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TryStatementBlockConst(reexport_for_generated_1.global.context, this.peer));
    }
    get hasFinalizerConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TryStatementHasFinalizerConst(reexport_for_generated_1.global.context, this.peer);
    }
    get catchClausesConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TryStatementCatchClausesConst(reexport_for_generated_1.global.context, this.peer));
    }
    get finallyCanCompleteNormallyConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TryStatementFinallyCanCompleteNormallyConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TryStatement = TryStatement;
function isTryStatement(node) {
    return node instanceof TryStatement;
}
exports.isTryStatement = isTryStatement;
if (!reexport_for_generated_1.nodeByType.has(146)) {
    reexport_for_generated_1.nodeByType.set(146, TryStatement);
}
//# sourceMappingURL=TryStatement.js.map