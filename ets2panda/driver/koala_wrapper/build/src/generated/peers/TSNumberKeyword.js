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
exports.isTSNumberKeyword = exports.TSNumberKeyword = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSNumberKeyword extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 89);
        super(pointer);
        console.warn("Warning: stub node TSNumberKeyword");
    }
    static createTSNumberKeyword() {
        return new TSNumberKeyword(reexport_for_generated_1.global.generatedEs2panda._CreateTSNumberKeyword(reexport_for_generated_1.global.context));
    }
    static updateTSNumberKeyword(original) {
        return new TSNumberKeyword(reexport_for_generated_1.global.generatedEs2panda._UpdateTSNumberKeyword(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.TSNumberKeyword = TSNumberKeyword;
function isTSNumberKeyword(node) {
    return node instanceof TSNumberKeyword;
}
exports.isTSNumberKeyword = isTSNumberKeyword;
if (!reexport_for_generated_1.nodeByType.has(89)) {
    reexport_for_generated_1.nodeByType.set(89, TSNumberKeyword);
}
//# sourceMappingURL=TSNumberKeyword.js.map