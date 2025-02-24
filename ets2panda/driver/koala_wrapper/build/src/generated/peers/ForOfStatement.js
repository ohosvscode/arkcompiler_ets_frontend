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
exports.isForOfStatement = exports.ForOfStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const LoopStatement_1 = require("./LoopStatement");
class ForOfStatement extends LoopStatement_1.LoopStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 32);
        super(pointer);
        console.warn("Warning: stub node ForOfStatement");
    }
    get left() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForOfStatementLeft(reexport_for_generated_1.global.context, this.peer));
    }
    get leftConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForOfStatementLeftConst(reexport_for_generated_1.global.context, this.peer));
    }
    get right() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForOfStatementRight(reexport_for_generated_1.global.context, this.peer));
    }
    get rightConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForOfStatementRightConst(reexport_for_generated_1.global.context, this.peer));
    }
    get body() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForOfStatementBody(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForOfStatementBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isAwaitConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ForOfStatementIsAwaitConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.ForOfStatement = ForOfStatement;
function isForOfStatement(node) {
    return node instanceof ForOfStatement;
}
exports.isForOfStatement = isForOfStatement;
if (!reexport_for_generated_1.nodeByType.has(32)) {
    reexport_for_generated_1.nodeByType.set(32, ForOfStatement);
}
//# sourceMappingURL=ForOfStatement.js.map