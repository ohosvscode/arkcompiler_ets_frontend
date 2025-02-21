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
exports.isTemplateLiteral = exports.TemplateLiteral = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TemplateLiteral extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 142);
        super(pointer);
        console.warn("Warning: stub node TemplateLiteral");
    }
    static createTemplateLiteral(quasis, quasisLen, expressions, expressionsLen, multilineString) {
        return new TemplateLiteral(reexport_for_generated_1.global.generatedEs2panda._CreateTemplateLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(quasis), quasisLen, (0, reexport_for_generated_1.passNodeArray)(expressions), expressionsLen, multilineString));
    }
    static updateTemplateLiteral(original, quasis, quasisLen, expressions, expressionsLen, multilineString) {
        return new TemplateLiteral(reexport_for_generated_1.global.generatedEs2panda._UpdateTemplateLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(quasis), quasisLen, (0, reexport_for_generated_1.passNodeArray)(expressions), expressionsLen, multilineString));
    }
    get quasisConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TemplateLiteralQuasisConst(reexport_for_generated_1.global.context, this.peer));
    }
    get expressionsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TemplateLiteralExpressionsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TemplateLiteral = TemplateLiteral;
function isTemplateLiteral(node) {
    return node instanceof TemplateLiteral;
}
exports.isTemplateLiteral = isTemplateLiteral;
if (!reexport_for_generated_1.nodeByType.has(142)) {
    reexport_for_generated_1.nodeByType.set(142, TemplateLiteral);
}
//# sourceMappingURL=TemplateLiteral.js.map