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
exports.isBooleanLiteral = exports.BooleanLiteral = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Literal_1 = require("./Literal");
class BooleanLiteral extends Literal_1.Literal {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 8);
        super(pointer);
        console.warn("Warning: stub node BooleanLiteral");
    }
    static createBooleanLiteral(value) {
        return new BooleanLiteral(reexport_for_generated_1.global.generatedEs2panda._CreateBooleanLiteral(reexport_for_generated_1.global.context, value));
    }
    static updateBooleanLiteral(original, value) {
        return new BooleanLiteral(reexport_for_generated_1.global.generatedEs2panda._UpdateBooleanLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), value));
    }
    get valueConst() {
        return reexport_for_generated_1.global.generatedEs2panda._BooleanLiteralValueConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.BooleanLiteral = BooleanLiteral;
function isBooleanLiteral(node) {
    return node instanceof BooleanLiteral;
}
exports.isBooleanLiteral = isBooleanLiteral;
if (!reexport_for_generated_1.nodeByType.has(8)) {
    reexport_for_generated_1.nodeByType.set(8, BooleanLiteral);
}
//# sourceMappingURL=BooleanLiteral.js.map