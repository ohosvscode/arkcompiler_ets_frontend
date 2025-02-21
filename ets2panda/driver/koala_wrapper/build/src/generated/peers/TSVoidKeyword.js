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
exports.isTSVoidKeyword = exports.TSVoidKeyword = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSVoidKeyword extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 93);
        super(pointer);
        console.warn("Warning: stub node TSVoidKeyword");
    }
    static createTSVoidKeyword() {
        return new TSVoidKeyword(reexport_for_generated_1.global.generatedEs2panda._CreateTSVoidKeyword(reexport_for_generated_1.global.context));
    }
    static updateTSVoidKeyword(original) {
        return new TSVoidKeyword(reexport_for_generated_1.global.generatedEs2panda._UpdateTSVoidKeyword(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.TSVoidKeyword = TSVoidKeyword;
function isTSVoidKeyword(node) {
    return node instanceof TSVoidKeyword;
}
exports.isTSVoidKeyword = isTSVoidKeyword;
if (!reexport_for_generated_1.nodeByType.has(93)) {
    reexport_for_generated_1.nodeByType.set(93, TSVoidKeyword);
}
//# sourceMappingURL=TSVoidKeyword.js.map