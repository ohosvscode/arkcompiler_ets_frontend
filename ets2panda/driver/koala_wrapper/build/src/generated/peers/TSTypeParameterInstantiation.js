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
exports.isTSTypeParameterInstantiation = exports.TSTypeParameterInstantiation = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TSTypeParameterInstantiation extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 119);
        super(pointer);
        console.warn("Warning: stub node TSTypeParameterInstantiation");
    }
    static createTSTypeParameterInstantiation(params, paramsLen) {
        return new TSTypeParameterInstantiation(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeParameterInstantiation(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(params), paramsLen));
    }
    static updateTSTypeParameterInstantiation(original, params, paramsLen) {
        return new TSTypeParameterInstantiation(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeParameterInstantiation(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(params), paramsLen));
    }
    get paramsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterInstantiationParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSTypeParameterInstantiation = TSTypeParameterInstantiation;
function isTSTypeParameterInstantiation(node) {
    return node instanceof TSTypeParameterInstantiation;
}
exports.isTSTypeParameterInstantiation = isTSTypeParameterInstantiation;
if (!reexport_for_generated_1.nodeByType.has(119)) {
    reexport_for_generated_1.nodeByType.set(119, TSTypeParameterInstantiation);
}
//# sourceMappingURL=TSTypeParameterInstantiation.js.map