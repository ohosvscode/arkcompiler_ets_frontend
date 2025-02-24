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
exports.isTSTypeQuery = exports.TSTypeQuery = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSTypeQuery extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 136);
        super(pointer);
        console.warn("Warning: stub node TSTypeQuery");
    }
    static createTSTypeQuery(exprName) {
        return new TSTypeQuery(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeQuery(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(exprName)));
    }
    static updateTSTypeQuery(original, exprName) {
        return new TSTypeQuery(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeQuery(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(exprName)));
    }
    get exprNameConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeQueryExprNameConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSTypeQuery = TSTypeQuery;
function isTSTypeQuery(node) {
    return node instanceof TSTypeQuery;
}
exports.isTSTypeQuery = isTSTypeQuery;
if (!reexport_for_generated_1.nodeByType.has(136)) {
    reexport_for_generated_1.nodeByType.set(136, TSTypeQuery);
}
//# sourceMappingURL=TSTypeQuery.js.map