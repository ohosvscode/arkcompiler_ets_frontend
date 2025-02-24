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
exports.isTSUnknownKeyword = exports.TSUnknownKeyword = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSUnknownKeyword extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 95);
        super(pointer);
        console.warn("Warning: stub node TSUnknownKeyword");
    }
    static createTSUnknownKeyword() {
        return new TSUnknownKeyword(reexport_for_generated_1.global.generatedEs2panda._CreateTSUnknownKeyword(reexport_for_generated_1.global.context));
    }
    static updateTSUnknownKeyword(original) {
        return new TSUnknownKeyword(reexport_for_generated_1.global.generatedEs2panda._UpdateTSUnknownKeyword(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.TSUnknownKeyword = TSUnknownKeyword;
function isTSUnknownKeyword(node) {
    return node instanceof TSUnknownKeyword;
}
exports.isTSUnknownKeyword = isTSUnknownKeyword;
if (!reexport_for_generated_1.nodeByType.has(95)) {
    reexport_for_generated_1.nodeByType.set(95, TSUnknownKeyword);
}
//# sourceMappingURL=TSUnknownKeyword.js.map