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
exports.isTSAnyKeyword = exports.TSAnyKeyword = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSAnyKeyword extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 90);
        super(pointer);
        console.warn("Warning: stub node TSAnyKeyword");
    }
    static createTSAnyKeyword() {
        return new TSAnyKeyword(reexport_for_generated_1.global.generatedEs2panda._CreateTSAnyKeyword(reexport_for_generated_1.global.context));
    }
    static updateTSAnyKeyword(original) {
        return new TSAnyKeyword(reexport_for_generated_1.global.generatedEs2panda._UpdateTSAnyKeyword(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.TSAnyKeyword = TSAnyKeyword;
function isTSAnyKeyword(node) {
    return node instanceof TSAnyKeyword;
}
exports.isTSAnyKeyword = isTSAnyKeyword;
if (!reexport_for_generated_1.nodeByType.has(90)) {
    reexport_for_generated_1.nodeByType.set(90, TSAnyKeyword);
}
//# sourceMappingURL=TSAnyKeyword.js.map