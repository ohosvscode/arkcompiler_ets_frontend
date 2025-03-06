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
exports.isTSTypeParameter = exports.TSTypeParameter = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TSTypeParameter extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 117);
        super(pointer);
        console.warn("Warning: stub node TSTypeParameter");
    }
    static createTSTypeParameter(name, constraint, defaultType) {
        return new TSTypeParameter(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeParameter(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(name), (0, reexport_for_generated_1.passNode)(constraint), (0, reexport_for_generated_1.passNode)(defaultType)));
    }
    static updateTSTypeParameter(original, name, constraint, defaultType) {
        return new TSTypeParameter(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeParameter(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(name), (0, reexport_for_generated_1.passNode)(constraint), (0, reexport_for_generated_1.passNode)(defaultType)));
    }
    static create1TSTypeParameter(name, constraint, defaultType, flags) {
        return new TSTypeParameter(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeParameter1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(name), (0, reexport_for_generated_1.passNode)(constraint), (0, reexport_for_generated_1.passNode)(defaultType), flags));
    }
    static update1TSTypeParameter(original, name, constraint, defaultType, flags) {
        return new TSTypeParameter(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeParameter1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(name), (0, reexport_for_generated_1.passNode)(constraint), (0, reexport_for_generated_1.passNode)(defaultType), flags));
    }
    get nameConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterNameConst(reexport_for_generated_1.global.context, this.peer));
    }
    get name() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterName(reexport_for_generated_1.global.context, this.peer));
    }
    get constraint() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterConstraint(reexport_for_generated_1.global.context, this.peer));
    }
    get constraintConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterConstraintConst(reexport_for_generated_1.global.context, this.peer));
    }
    get defaultTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterDefaultTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSTypeParameterAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSTypeParameter = TSTypeParameter;
function isTSTypeParameter(node) {
    return node instanceof TSTypeParameter;
}
exports.isTSTypeParameter = isTSTypeParameter;
if (!reexport_for_generated_1.nodeByType.has(117)) {
    reexport_for_generated_1.nodeByType.set(117, TSTypeParameter);
}
//# sourceMappingURL=TSTypeParameter.js.map