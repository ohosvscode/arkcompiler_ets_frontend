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
exports.isVariableDeclarator = exports.VariableDeclarator = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypedStatement_1 = require("./TypedStatement");
class VariableDeclarator extends TypedStatement_1.TypedStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 150);
        super(pointer);
        console.warn("Warning: stub node VariableDeclarator");
    }
    static createVariableDeclarator(flag, ident) {
        return new VariableDeclarator(reexport_for_generated_1.global.generatedEs2panda._CreateVariableDeclarator(reexport_for_generated_1.global.context, flag, (0, reexport_for_generated_1.passNode)(ident)));
    }
    static updateVariableDeclarator(original, flag, ident) {
        return new VariableDeclarator(reexport_for_generated_1.global.generatedEs2panda._UpdateVariableDeclarator(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), flag, (0, reexport_for_generated_1.passNode)(ident)));
    }
    static create1VariableDeclarator(flag, ident, init) {
        return new VariableDeclarator(reexport_for_generated_1.global.generatedEs2panda._CreateVariableDeclarator1(reexport_for_generated_1.global.context, flag, (0, reexport_for_generated_1.passNode)(ident), (0, reexport_for_generated_1.passNode)(init)));
    }
    static update1VariableDeclarator(original, flag, ident, init) {
        return new VariableDeclarator(reexport_for_generated_1.global.generatedEs2panda._UpdateVariableDeclarator1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), flag, (0, reexport_for_generated_1.passNode)(ident), (0, reexport_for_generated_1.passNode)(init)));
    }
    get init() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._VariableDeclaratorInit(reexport_for_generated_1.global.context, this.peer));
    }
    get initConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._VariableDeclaratorInitConst(reexport_for_generated_1.global.context, this.peer));
    }
    get id() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._VariableDeclaratorId(reexport_for_generated_1.global.context, this.peer));
    }
    get idConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._VariableDeclaratorIdConst(reexport_for_generated_1.global.context, this.peer));
    }
    get flag() {
        return reexport_for_generated_1.global.generatedEs2panda._VariableDeclaratorFlag(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.VariableDeclarator = VariableDeclarator;
function isVariableDeclarator(node) {
    return node instanceof VariableDeclarator;
}
exports.isVariableDeclarator = isVariableDeclarator;
if (!reexport_for_generated_1.nodeByType.has(150)) {
    reexport_for_generated_1.nodeByType.set(150, VariableDeclarator);
}
//# sourceMappingURL=VariableDeclarator.js.map