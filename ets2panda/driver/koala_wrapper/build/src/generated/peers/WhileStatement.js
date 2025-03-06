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
exports.isWhileStatement = exports.WhileStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const LoopStatement_1 = require("./LoopStatement");
class WhileStatement extends LoopStatement_1.LoopStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 151);
        super(pointer);
        console.warn("Warning: stub node WhileStatement");
    }
    get testConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._WhileStatementTestConst(reexport_for_generated_1.global.context, this.peer));
    }
    get test() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._WhileStatementTest(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._WhileStatementBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get body() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._WhileStatementBody(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.WhileStatement = WhileStatement;
function isWhileStatement(node) {
    return node instanceof WhileStatement;
}
exports.isWhileStatement = isWhileStatement;
if (!reexport_for_generated_1.nodeByType.has(151)) {
    reexport_for_generated_1.nodeByType.set(151, WhileStatement);
}
//# sourceMappingURL=WhileStatement.js.map