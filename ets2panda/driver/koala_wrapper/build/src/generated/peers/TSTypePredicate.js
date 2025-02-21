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
exports.isTSTypePredicate = exports.TSTypePredicate = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSTypePredicate extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 120);
        super(pointer);
        console.warn("Warning: stub node TSTypePredicate");
    }
    static createTSTypePredicate(parameterName, typeAnnotation, asserts) {
        return new TSTypePredicate(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypePredicate(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(parameterName), (0, reexport_for_generated_1.passNode)(typeAnnotation), asserts));
    }
    static updateTSTypePredicate(original, parameterName, typeAnnotation, asserts) {
        return new TSTypePredicate(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypePredicate(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(parameterName), (0, reexport_for_generated_1.passNode)(typeAnnotation), asserts));
    }
    get parameterNameConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypePredicateParameterNameConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypePredicateTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
    get assertsConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSTypePredicateAssertsConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSTypePredicate = TSTypePredicate;
function isTSTypePredicate(node) {
    return node instanceof TSTypePredicate;
}
exports.isTSTypePredicate = isTSTypePredicate;
if (!reexport_for_generated_1.nodeByType.has(120)) {
    reexport_for_generated_1.nodeByType.set(120, TSTypePredicate);
}
//# sourceMappingURL=TSTypePredicate.js.map