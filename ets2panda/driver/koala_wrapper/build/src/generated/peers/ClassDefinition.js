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
exports.isClassDefinition = exports.ClassDefinition = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypedAstNode_1 = require("./TypedAstNode");
class ClassDefinition extends TypedAstNode_1.TypedAstNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 14);
        super(pointer);
        console.warn("Warning: stub node ClassDefinition");
    }
    static createClassDefinition(ident, typeParams, superTypeParams, _implements, implementsLen, ctor, superClass, body, bodyLen, modifiers, flags) {
        return new ClassDefinition(reexport_for_generated_1.global.generatedEs2panda._CreateClassDefinition(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(ident), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(superTypeParams), (0, reexport_for_generated_1.passNodeArray)(_implements), implementsLen, (0, reexport_for_generated_1.passNode)(ctor), (0, reexport_for_generated_1.passNode)(superClass), (0, reexport_for_generated_1.passNodeArray)(body), bodyLen, modifiers, flags));
    }
    static updateClassDefinition(original, ident, typeParams, superTypeParams, _implements, implementsLen, ctor, superClass, body, bodyLen, modifiers, flags) {
        return new ClassDefinition(reexport_for_generated_1.global.generatedEs2panda._UpdateClassDefinition(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(ident), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(superTypeParams), (0, reexport_for_generated_1.passNodeArray)(_implements), implementsLen, (0, reexport_for_generated_1.passNode)(ctor), (0, reexport_for_generated_1.passNode)(superClass), (0, reexport_for_generated_1.passNodeArray)(body), bodyLen, modifiers, flags));
    }
    static create1ClassDefinition(ident, body, bodyLen, modifiers, flags) {
        return new ClassDefinition(reexport_for_generated_1.global.generatedEs2panda._CreateClassDefinition1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(ident), (0, reexport_for_generated_1.passNodeArray)(body), bodyLen, modifiers, flags));
    }
    static update1ClassDefinition(original, ident, body, bodyLen, modifiers, flags) {
        return new ClassDefinition(reexport_for_generated_1.global.generatedEs2panda._UpdateClassDefinition1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(ident), (0, reexport_for_generated_1.passNodeArray)(body), bodyLen, modifiers, flags));
    }
    static create2ClassDefinition(ident, modifiers, flags) {
        return new ClassDefinition(reexport_for_generated_1.global.generatedEs2panda._CreateClassDefinition2(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(ident), modifiers, flags));
    }
    static update2ClassDefinition(original, ident, modifiers, flags) {
        return new ClassDefinition(reexport_for_generated_1.global.generatedEs2panda._UpdateClassDefinition2(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(ident), modifiers, flags));
    }
    get identConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIdentConst(reexport_for_generated_1.global.context, this.peer));
    }
    get ident() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIdent(reexport_for_generated_1.global.context, this.peer));
    }
    get internalNameConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionInternalNameConst(reexport_for_generated_1.global.context, this.peer);
    }
    get super() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionSuper(reexport_for_generated_1.global.context, this.peer));
    }
    get superConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionSuperConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isGlobalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsGlobalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isLocalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsLocalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isExternConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsExternConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isFromExternalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsFromExternalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isInnerConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsInnerConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isGlobalInitializedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsGlobalInitializedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isClassDefinitionCheckedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsClassDefinitionCheckedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isAnonymousConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsAnonymousConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isNamespaceTransformedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsNamespaceTransformedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isModuleConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionIsModuleConst(reexport_for_generated_1.global.context, this.peer);
    }
    get modifiersConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionModifiersConst(reexport_for_generated_1.global.context, this.peer);
    }
    get body() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionBody(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get ctor() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionCtor(reexport_for_generated_1.global.context, this.peer));
    }
    get implements() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionImplements(reexport_for_generated_1.global.context, this.peer));
    }
    get implementsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionImplementsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get superTypeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionSuperTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get superTypeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionSuperTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get localTypeCounter() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionLocalTypeCounter(reexport_for_generated_1.global.context, this.peer);
    }
    get localIndexConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionLocalIndexConst(reexport_for_generated_1.global.context, this.peer);
    }
    get localPrefixConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionLocalPrefixConst(reexport_for_generated_1.global.context, this.peer);
    }
    get origEnumDeclConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionOrigEnumDeclConst(reexport_for_generated_1.global.context, this.peer));
    }
    get getAnonClass() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionGetAnonClass(reexport_for_generated_1.global.context, this.peer));
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassDefinitionAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ClassDefinition = ClassDefinition;
function isClassDefinition(node) {
    return node instanceof ClassDefinition;
}
exports.isClassDefinition = isClassDefinition;
if (!reexport_for_generated_1.nodeByType.has(14)) {
    reexport_for_generated_1.nodeByType.set(14, ClassDefinition);
}
//# sourceMappingURL=ClassDefinition.js.map