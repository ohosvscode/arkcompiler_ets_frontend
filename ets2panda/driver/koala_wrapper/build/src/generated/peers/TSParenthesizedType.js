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
exports.isTSParenthesizedType = exports.TSParenthesizedType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSParenthesizedType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 107);
        super(pointer);
        console.warn("Warning: stub node TSParenthesizedType");
    }
    static createTSParenthesizedType(type) {
        return new TSParenthesizedType(reexport_for_generated_1.global.generatedEs2panda._CreateTSParenthesizedType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(type)));
    }
    static updateTSParenthesizedType(original, type) {
        return new TSParenthesizedType(reexport_for_generated_1.global.generatedEs2panda._UpdateTSParenthesizedType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(type)));
    }
    get typeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSParenthesizedTypeTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSParenthesizedType = TSParenthesizedType;
function isTSParenthesizedType(node) {
    return node instanceof TSParenthesizedType;
}
exports.isTSParenthesizedType = isTSParenthesizedType;
if (!reexport_for_generated_1.nodeByType.has(107)) {
    reexport_for_generated_1.nodeByType.set(107, TSParenthesizedType);
}
//# sourceMappingURL=TSParenthesizedType.js.map