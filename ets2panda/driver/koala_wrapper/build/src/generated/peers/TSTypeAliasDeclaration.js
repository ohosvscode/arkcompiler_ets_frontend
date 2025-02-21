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
exports.isTSTypeAliasDeclaration = exports.TSTypeAliasDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const AnnotatedStatement_1 = require("./AnnotatedStatement");
class TSTypeAliasDeclaration extends AnnotatedStatement_1.AnnotatedStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 126);
        super(pointer);
        console.warn("Warning: stub node TSTypeAliasDeclaration");
    }
    static createTSTypeAliasDeclaration(id, typeParams, typeAnnotation) {
        return new TSTypeAliasDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeAliasDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(id), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(typeAnnotation)));
    }
    static updateTSTypeAliasDeclaration(original, id, typeParams, typeAnnotation) {
        return new TSTypeAliasDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeAliasDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(id), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(typeAnnotation)));
    }
    static create1TSTypeAliasDeclaration(id) {
        return new TSTypeAliasDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateTSTypeAliasDeclaration1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(id)));
    }
    static update1TSTypeAliasDeclaration(original, id) {
        return new TSTypeAliasDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateTSTypeAliasDeclaration1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(id)));
    }
    get id() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeAliasDeclarationId(reexport_for_generated_1.global.context, this.peer));
    }
    get idConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeAliasDeclarationIdConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeAliasDeclarationTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get decoratorsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSTypeAliasDeclarationDecoratorsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSTypeAliasDeclarationAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSTypeAliasDeclarationAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSTypeAliasDeclarationTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSTypeAliasDeclaration = TSTypeAliasDeclaration;
function isTSTypeAliasDeclaration(node) {
    return node instanceof TSTypeAliasDeclaration;
}
exports.isTSTypeAliasDeclaration = isTSTypeAliasDeclaration;
if (!reexport_for_generated_1.nodeByType.has(126)) {
    reexport_for_generated_1.nodeByType.set(126, TSTypeAliasDeclaration);
}
//# sourceMappingURL=TSTypeAliasDeclaration.js.map