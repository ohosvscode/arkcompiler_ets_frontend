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
exports.isRegExpLiteral = exports.RegExpLiteral = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Literal_1 = require("./Literal");
class RegExpLiteral extends Literal_1.Literal {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 56);
        super(pointer);
        console.warn("Warning: stub node RegExpLiteral");
    }
    static createRegExpLiteral(pattern, flags, flagsStr) {
        return new RegExpLiteral(reexport_for_generated_1.global.generatedEs2panda._CreateRegExpLiteral(reexport_for_generated_1.global.context, pattern, flags, flagsStr));
    }
    static updateRegExpLiteral(original, pattern, flags, flagsStr) {
        return new RegExpLiteral(reexport_for_generated_1.global.generatedEs2panda._UpdateRegExpLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), pattern, flags, flagsStr));
    }
    get patternConst() {
        return reexport_for_generated_1.global.generatedEs2panda._RegExpLiteralPatternConst(reexport_for_generated_1.global.context, this.peer);
    }
    get flagsConst() {
        return reexport_for_generated_1.global.generatedEs2panda._RegExpLiteralFlagsConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.RegExpLiteral = RegExpLiteral;
function isRegExpLiteral(node) {
    return node instanceof RegExpLiteral;
}
exports.isRegExpLiteral = isRegExpLiteral;
if (!reexport_for_generated_1.nodeByType.has(56)) {
    reexport_for_generated_1.nodeByType.set(56, RegExpLiteral);
}
//# sourceMappingURL=RegExpLiteral.js.map