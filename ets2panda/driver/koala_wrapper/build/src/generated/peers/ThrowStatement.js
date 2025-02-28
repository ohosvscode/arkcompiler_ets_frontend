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
exports.isThrowStatement = exports.ThrowStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ThrowStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 145);
        super(pointer);
        console.warn("Warning: stub node ThrowStatement");
    }
    static createThrowStatement(argument) {
        return new ThrowStatement(reexport_for_generated_1.global.generatedEs2panda._CreateThrowStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(argument)));
    }
    static updateThrowStatement(original, argument) {
        return new ThrowStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateThrowStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(argument)));
    }
    get argumentConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ThrowStatementArgumentConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ThrowStatement = ThrowStatement;
function isThrowStatement(node) {
    return node instanceof ThrowStatement;
}
exports.isThrowStatement = isThrowStatement;
if (!reexport_for_generated_1.nodeByType.has(145)) {
    reexport_for_generated_1.nodeByType.set(145, ThrowStatement);
}
//# sourceMappingURL=ThrowStatement.js.map