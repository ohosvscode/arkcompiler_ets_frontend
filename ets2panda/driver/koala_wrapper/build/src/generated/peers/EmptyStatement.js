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
exports.isEmptyStatement = exports.EmptyStatement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class EmptyStatement extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 25);
        super(pointer);
        console.warn("Warning: stub node EmptyStatement");
    }
    static createEmptyStatement() {
        return new EmptyStatement(reexport_for_generated_1.global.generatedEs2panda._CreateEmptyStatement(reexport_for_generated_1.global.context));
    }
    static updateEmptyStatement(original) {
        return new EmptyStatement(reexport_for_generated_1.global.generatedEs2panda._UpdateEmptyStatement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.EmptyStatement = EmptyStatement;
function isEmptyStatement(node) {
    return node instanceof EmptyStatement;
}
exports.isEmptyStatement = isEmptyStatement;
if (!reexport_for_generated_1.nodeByType.has(25)) {
    reexport_for_generated_1.nodeByType.set(25, EmptyStatement);
}
//# sourceMappingURL=EmptyStatement.js.map