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
exports.isTSExternalModuleReference = exports.TSExternalModuleReference = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TSExternalModuleReference extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 88);
        super(pointer);
        console.warn("Warning: stub node TSExternalModuleReference");
    }
    static createTSExternalModuleReference(expr) {
        return new TSExternalModuleReference(reexport_for_generated_1.global.generatedEs2panda._CreateTSExternalModuleReference(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr)));
    }
    static updateTSExternalModuleReference(original, expr) {
        return new TSExternalModuleReference(reexport_for_generated_1.global.generatedEs2panda._UpdateTSExternalModuleReference(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr)));
    }
    get exprConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSExternalModuleReferenceExprConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSExternalModuleReference = TSExternalModuleReference;
function isTSExternalModuleReference(node) {
    return node instanceof TSExternalModuleReference;
}
exports.isTSExternalModuleReference = isTSExternalModuleReference;
if (!reexport_for_generated_1.nodeByType.has(88)) {
    reexport_for_generated_1.nodeByType.set(88, TSExternalModuleReference);
}
//# sourceMappingURL=TSExternalModuleReference.js.map