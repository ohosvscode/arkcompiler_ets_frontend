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
exports.isForUpdateStatement = exports.ForUpdateStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const LoopStatement_1 = require("./LoopStatement");
class ForUpdateStatement extends LoopStatement_1.LoopStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 33);
        super(pointer);
        console.warn("Warning: stub node ForUpdateStatement");
    }
    get init() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForUpdateStatementInit(reexport_for_generated_1.global.context, this.peer));
    }
    get initConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForUpdateStatementInitConst(reexport_for_generated_1.global.context, this.peer));
    }
    get test() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForUpdateStatementTest(reexport_for_generated_1.global.context, this.peer));
    }
    get testConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForUpdateStatementTestConst(reexport_for_generated_1.global.context, this.peer));
    }
    get updateConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForUpdateStatementUpdateConst(reexport_for_generated_1.global.context, this.peer));
    }
    get body() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForUpdateStatementBody(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ForUpdateStatementBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ForUpdateStatement = ForUpdateStatement;
function isForUpdateStatement(node) {
    return node instanceof ForUpdateStatement;
}
exports.isForUpdateStatement = isForUpdateStatement;
if (!reexport_for_generated_1.nodeByType.has(33)) {
    reexport_for_generated_1.nodeByType.set(33, ForUpdateStatement);
}
//# sourceMappingURL=ForUpdateStatement.js.map