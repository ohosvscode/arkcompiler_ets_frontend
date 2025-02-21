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
exports.isCatchClause = exports.CatchClause = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypedStatement_1 = require("./TypedStatement");
class CatchClause extends TypedStatement_1.TypedStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 11);
        super(pointer);
        console.warn("Warning: stub node CatchClause");
    }
    static createCatchClause(param, body) {
        return new CatchClause(reexport_for_generated_1.global.generatedEs2panda._CreateCatchClause(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(param), (0, reexport_for_generated_1.passNode)(body)));
    }
    static updateCatchClause(original, param, body) {
        return new CatchClause(reexport_for_generated_1.global.generatedEs2panda._UpdateCatchClause(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(param), (0, reexport_for_generated_1.passNode)(body)));
    }
    get param() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._CatchClauseParam(reexport_for_generated_1.global.context, this.peer));
    }
    get paramConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._CatchClauseParamConst(reexport_for_generated_1.global.context, this.peer));
    }
    get body() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._CatchClauseBody(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._CatchClauseBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.CatchClause = CatchClause;
function isCatchClause(node) {
    return node instanceof CatchClause;
}
exports.isCatchClause = isCatchClause;
if (!reexport_for_generated_1.nodeByType.has(11)) {
    reexport_for_generated_1.nodeByType.set(11, CatchClause);
}
//# sourceMappingURL=CatchClause.js.map