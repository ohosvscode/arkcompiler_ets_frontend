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
exports.isAssertStatement = exports.AssertStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class AssertStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 3);
        super(pointer);
        console.warn("Warning: stub node AssertStatement");
    }
    static createAssertStatement(test, second) {
        return new AssertStatement(reexport_for_generated_1.global.generatedEs2panda._CreateAssertStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(test), (0, reexport_for_generated_1.passNode)(second)));
    }
    static updateAssertStatement(original, test, second) {
        return new AssertStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateAssertStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(test), (0, reexport_for_generated_1.passNode)(second)));
    }
    get testConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AssertStatementTestConst(reexport_for_generated_1.global.context, this.peer));
    }
    get test() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AssertStatementTest(reexport_for_generated_1.global.context, this.peer));
    }
    get secondConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AssertStatementSecondConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.AssertStatement = AssertStatement;
function isAssertStatement(node) {
    return node instanceof AssertStatement;
}
exports.isAssertStatement = isAssertStatement;
if (!reexport_for_generated_1.nodeByType.has(3)) {
    reexport_for_generated_1.nodeByType.set(3, AssertStatement);
}
//# sourceMappingURL=AssertStatement.js.map