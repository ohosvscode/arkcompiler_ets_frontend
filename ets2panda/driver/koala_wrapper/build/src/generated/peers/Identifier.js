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
exports.isIdentifier = exports.Identifier = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const AnnotatedExpression_1 = require("./AnnotatedExpression");
class Identifier extends AnnotatedExpression_1.AnnotatedExpression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 36);
        super(pointer);
        console.warn("Warning: stub node Identifier");
    }
    static createIdentifier() {
        return new Identifier(reexport_for_generated_1.global.generatedEs2panda._CreateIdentifier(reexport_for_generated_1.global.context));
    }
    static updateIdentifier(original) {
        return new Identifier(reexport_for_generated_1.global.generatedEs2panda._UpdateIdentifier(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
    static create1Identifier(name) {
        return new Identifier(reexport_for_generated_1.global.generatedEs2panda._CreateIdentifier1(reexport_for_generated_1.global.context, name));
    }
    static update1Identifier(original, name) {
        return new Identifier(reexport_for_generated_1.global.generatedEs2panda._UpdateIdentifier1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), name));
    }
    static create2Identifier(name, typeAnnotation) {
        return new Identifier(reexport_for_generated_1.global.generatedEs2panda._CreateIdentifier2(reexport_for_generated_1.global.context, name, (0, reexport_for_generated_1.passNode)(typeAnnotation)));
    }
    static update2Identifier(original, name, typeAnnotation) {
        return new Identifier(reexport_for_generated_1.global.generatedEs2panda._UpdateIdentifier2(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), name, (0, reexport_for_generated_1.passNode)(typeAnnotation)));
    }
    get nameConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierNameConst(reexport_for_generated_1.global.context, this.peer);
    }
    get name() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierName(reexport_for_generated_1.global.context, this.peer);
    }
    get decoratorsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._IdentifierDecoratorsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isErrorPlaceHolderConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsErrorPlaceHolderConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isOptionalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsOptionalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isReferenceConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsReferenceConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isTdzConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsTdzConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isAccessorConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsAccessorConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isMutatorConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsMutatorConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isReceiverConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsReceiverConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isPrivateIdentConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsPrivateIdentConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isIgnoreBoxConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsIgnoreBoxConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isAnnotationDeclConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsAnnotationDeclConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isAnnotationUsageConst() {
        return reexport_for_generated_1.global.generatedEs2panda._IdentifierIsAnnotationUsageConst(reexport_for_generated_1.global.context, this.peer);
    }
    get typeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._IdentifierTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.Identifier = Identifier;
function isIdentifier(node) {
    return node instanceof Identifier;
}
exports.isIdentifier = isIdentifier;
if (!reexport_for_generated_1.nodeByType.has(36)) {
    reexport_for_generated_1.nodeByType.set(36, Identifier);
}
//# sourceMappingURL=Identifier.js.map