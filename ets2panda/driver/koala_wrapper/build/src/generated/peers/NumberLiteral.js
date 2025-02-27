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
exports.isNumberLiteral = exports.NumberLiteral = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Literal_1 = require("./Literal");
class NumberLiteral extends Literal_1.Literal {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 52);
        super(pointer);
        console.warn("Warning: stub node NumberLiteral");
    }
    get strConst() {
        return reexport_for_generated_1.global.generatedEs2panda._NumberLiteralStrConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.NumberLiteral = NumberLiteral;
function isNumberLiteral(node) {
    return node instanceof NumberLiteral;
}
exports.isNumberLiteral = isNumberLiteral;
if (!reexport_for_generated_1.nodeByType.has(52)) {
    reexport_for_generated_1.nodeByType.set(52, NumberLiteral);
}
//# sourceMappingURL=NumberLiteral.js.map