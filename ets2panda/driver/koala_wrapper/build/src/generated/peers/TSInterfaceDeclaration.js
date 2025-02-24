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
exports.isTSInterfaceDeclaration = exports.TSInterfaceDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypedStatement_1 = require("./TypedStatement");
class TSInterfaceDeclaration extends TypedStatement_1.TypedStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 130);
        super(pointer);
        console.warn("Warning: stub node TSInterfaceDeclaration");
    }
    static createTSInterfaceDeclaration(_extends, extendsLen, id, typeParams, body, isStatic, isExternal) {
        return new TSInterfaceDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateTSInterfaceDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(_extends), extendsLen, (0, reexport_for_generated_1.passNode)(id), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(body), isStatic, isExternal));
    }
    static updateTSInterfaceDeclaration(original, _extends, extendsLen, id, typeParams, body, isStatic, isExternal) {
        return new TSInterfaceDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateTSInterfaceDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(_extends), extendsLen, (0, reexport_for_generated_1.passNode)(id), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(body), isStatic, isExternal));
    }
    get body() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationBody(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get id() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationId(reexport_for_generated_1.global.context, this.peer));
    }
    get idConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationIdConst(reexport_for_generated_1.global.context, this.peer));
    }
    get internalNameConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationInternalNameConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isStaticConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationIsStaticConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isFromExternalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationIsFromExternalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get extends() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationExtends(reexport_for_generated_1.global.context, this.peer));
    }
    get extendsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationExtendsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get decoratorsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationDecoratorsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get getAnonClass() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationGetAnonClass(reexport_for_generated_1.global.context, this.peer));
    }
    get getAnonClassConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationGetAnonClassConst(reexport_for_generated_1.global.context, this.peer));
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceDeclarationAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSInterfaceDeclaration = TSInterfaceDeclaration;
function isTSInterfaceDeclaration(node) {
    return node instanceof TSInterfaceDeclaration;
}
exports.isTSInterfaceDeclaration = isTSInterfaceDeclaration;
if (!reexport_for_generated_1.nodeByType.has(130)) {
    reexport_for_generated_1.nodeByType.set(130, TSInterfaceDeclaration);
}
//# sourceMappingURL=TSInterfaceDeclaration.js.map