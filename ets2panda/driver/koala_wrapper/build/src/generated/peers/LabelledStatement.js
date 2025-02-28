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
exports.isLabelledStatement = exports.LabelledStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class LabelledStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 44);
        super(pointer);
        console.warn("Warning: stub node LabelledStatement");
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._LabelledStatementBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get identConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._LabelledStatementIdentConst(reexport_for_generated_1.global.context, this.peer));
    }
    get ident() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._LabelledStatementIdent(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.LabelledStatement = LabelledStatement;
function isLabelledStatement(node) {
    return node instanceof LabelledStatement;
}
exports.isLabelledStatement = isLabelledStatement;
if (!reexport_for_generated_1.nodeByType.has(44)) {
    reexport_for_generated_1.nodeByType.set(44, LabelledStatement);
}
//# sourceMappingURL=LabelledStatement.js.map