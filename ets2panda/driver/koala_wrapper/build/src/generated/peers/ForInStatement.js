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
exports.isForInStatement = exports.ForInStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const LoopStatement_1 = require("./LoopStatement");
class ForInStatement extends LoopStatement_1.LoopStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 31);
        super(pointer);
        console.warn("Warning: stub node ForInStatement");
    }
    get left() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForInStatementLeft(reexport_for_generated_1.global.context, this.peer));
    }
    get leftConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForInStatementLeftConst(reexport_for_generated_1.global.context, this.peer));
    }
    get right() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForInStatementRight(reexport_for_generated_1.global.context, this.peer));
    }
    get rightConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForInStatementRightConst(reexport_for_generated_1.global.context, this.peer));
    }
    get body() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForInStatementBody(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForInStatementBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ForInStatement = ForInStatement;
function isForInStatement(node) {
    return node instanceof ForInStatement;
}
exports.isForInStatement = isForInStatement;
if (!reexport_for_generated_1.nodeByType.has(31)) {
    reexport_for_generated_1.nodeByType.set(31, ForInStatement);
}
//# sourceMappingURL=ForInStatement.js.map