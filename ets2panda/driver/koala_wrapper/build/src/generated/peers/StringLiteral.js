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
exports.isStringLiteral = exports.StringLiteral = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Literal_1 = require("./Literal");
class StringLiteral extends Literal_1.Literal {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 61);
        super(pointer);
        console.warn("Warning: stub node StringLiteral");
    }
    static updateStringLiteral(original) {
        return new StringLiteral(reexport_for_generated_1.global.generatedEs2panda._UpdateStringLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
    static create1StringLiteral(str) {
        return new StringLiteral(reexport_for_generated_1.global.generatedEs2panda._CreateStringLiteral1(reexport_for_generated_1.global.context, str));
    }
    static update1StringLiteral(original, str) {
        return new StringLiteral(reexport_for_generated_1.global.generatedEs2panda._UpdateStringLiteral1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), str));
    }
    get strConst() {
        return reexport_for_generated_1.global.generatedEs2panda._StringLiteralStrConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.StringLiteral = StringLiteral;
function isStringLiteral(node) {
    return node instanceof StringLiteral;
}
exports.isStringLiteral = isStringLiteral;
if (!reexport_for_generated_1.nodeByType.has(61)) {
    reexport_for_generated_1.nodeByType.set(61, StringLiteral);
}
//# sourceMappingURL=StringLiteral.js.map