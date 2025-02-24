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
exports.isTSTypeParameterDeclaration = exports.TSTypeParameterDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TSTypeParameterDeclaration extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 118);
        super(pointer);
        console.warn("Warning: stub node TSTypeParameterDeclaration");
    }
    static createTSTypeParameterDeclaration(params, paramsLen, requiredParams) {
        return new TSTypeParameterDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeParameterDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(params), paramsLen, requiredParams));
    }
    static updateTSTypeParameterDeclaration(original, params, paramsLen, requiredParams) {
        return new TSTypeParameterDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeParameterDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(params), paramsLen, requiredParams));
    }
    get paramsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterDeclarationParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get requiredParamsConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterDeclarationRequiredParamsConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSTypeParameterDeclaration = TSTypeParameterDeclaration;
function isTSTypeParameterDeclaration(node) {
    return node instanceof TSTypeParameterDeclaration;
}
exports.isTSTypeParameterDeclaration = isTSTypeParameterDeclaration;
if (!reexport_for_generated_1.nodeByType.has(118)) {
    reexport_for_generated_1.nodeByType.set(118, TSTypeParameterDeclaration);
}
//# sourceMappingURL=TSTypeParameterDeclaration.js.map