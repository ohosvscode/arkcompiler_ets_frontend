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
exports.isSwitchStatement = exports.SwitchStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class SwitchStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 85);
        super(pointer);
        console.warn("Warning: stub node SwitchStatement");
    }
    static createSwitchStatement(discriminant, cases, casesLen) {
        return new SwitchStatement(reexport_for_generated_1.global.generatedEs2panda._CreateSwitchStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(discriminant), (0, reexport_for_generated_1.passNodeArray)(cases), casesLen));
    }
    static updateSwitchStatement(original, discriminant, cases, casesLen) {
        return new SwitchStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateSwitchStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(discriminant), (0, reexport_for_generated_1.passNodeArray)(cases), casesLen));
    }
    get discriminantConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._SwitchStatementDiscriminantConst(reexport_for_generated_1.global.context, this.peer));
    }
    get discriminant() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._SwitchStatementDiscriminant(reexport_for_generated_1.global.context, this.peer));
    }
    get casesConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._SwitchStatementCasesConst(reexport_for_generated_1.global.context, this.peer));
    }
    get cases() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._SwitchStatementCases(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.SwitchStatement = SwitchStatement;
function isSwitchStatement(node) {
    return node instanceof SwitchStatement;
}
exports.isSwitchStatement = isSwitchStatement;
if (!reexport_for_generated_1.nodeByType.has(85)) {
    reexport_for_generated_1.nodeByType.set(85, SwitchStatement);
}
//# sourceMappingURL=SwitchStatement.js.map