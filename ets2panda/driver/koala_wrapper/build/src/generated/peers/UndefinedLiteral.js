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
exports.isUndefinedLiteral = exports.UndefinedLiteral = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Literal_1 = require("./Literal");
class UndefinedLiteral extends Literal_1.Literal {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 51);
        super(pointer);
        console.warn("Warning: stub node UndefinedLiteral");
    }
    static createUndefinedLiteral() {
        return new UndefinedLiteral(reexport_for_generated_1.global.generatedEs2panda._CreateUndefinedLiteral(reexport_for_generated_1.global.context));
    }
    static updateUndefinedLiteral(original) {
        return new UndefinedLiteral(reexport_for_generated_1.global.generatedEs2panda._UpdateUndefinedLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.UndefinedLiteral = UndefinedLiteral;
function isUndefinedLiteral(node) {
    return node instanceof UndefinedLiteral;
}
exports.isUndefinedLiteral = isUndefinedLiteral;
if (!reexport_for_generated_1.nodeByType.has(51)) {
    reexport_for_generated_1.nodeByType.set(51, UndefinedLiteral);
}
//# sourceMappingURL=UndefinedLiteral.js.map