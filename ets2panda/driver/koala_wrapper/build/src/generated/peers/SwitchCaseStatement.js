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
exports.isSwitchCaseStatement = exports.SwitchCaseStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class SwitchCaseStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 84);
        super(pointer);
        console.warn("Warning: stub node SwitchCaseStatement");
    }
    get test() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._SwitchCaseStatementTest(reexport_for_generated_1.global.context, this.peer));
    }
    get testConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._SwitchCaseStatementTestConst(reexport_for_generated_1.global.context, this.peer));
    }
    get consequentConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._SwitchCaseStatementConsequentConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.SwitchCaseStatement = SwitchCaseStatement;
function isSwitchCaseStatement(node) {
    return node instanceof SwitchCaseStatement;
}
exports.isSwitchCaseStatement = isSwitchCaseStatement;
if (!reexport_for_generated_1.nodeByType.has(84)) {
    reexport_for_generated_1.nodeByType.set(84, SwitchCaseStatement);
}
//# sourceMappingURL=SwitchCaseStatement.js.map