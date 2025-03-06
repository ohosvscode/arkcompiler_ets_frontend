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
exports.isExportNamedDeclaration = exports.ExportNamedDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ExportNamedDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 28);
        super(pointer);
        console.warn("Warning: stub node ExportNamedDeclaration");
    }
    static createExportNamedDeclaration(source, specifiers, specifiersLen) {
        return new ExportNamedDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateExportNamedDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(source), (0, reexport_for_generated_1.passNodeArray)(specifiers), specifiersLen));
    }
    static updateExportNamedDeclaration(original, source, specifiers, specifiersLen) {
        return new ExportNamedDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateExportNamedDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(source), (0, reexport_for_generated_1.passNodeArray)(specifiers), specifiersLen));
    }
    static create1ExportNamedDeclaration(decl, specifiers, specifiersLen) {
        return new ExportNamedDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateExportNamedDeclaration1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(decl), (0, reexport_for_generated_1.passNodeArray)(specifiers), specifiersLen));
    }
    static update1ExportNamedDeclaration(original, decl, specifiers, specifiersLen) {
        return new ExportNamedDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateExportNamedDeclaration1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(decl), (0, reexport_for_generated_1.passNodeArray)(specifiers), specifiersLen));
    }
    static create2ExportNamedDeclaration(decl) {
        return new ExportNamedDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateExportNamedDeclaration2(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(decl)));
    }
    static update2ExportNamedDeclaration(original, decl) {
        return new ExportNamedDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateExportNamedDeclaration2(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(decl)));
    }
    get declConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ExportNamedDeclarationDeclConst(reexport_for_generated_1.global.context, this.peer));
    }
    get sourceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ExportNamedDeclarationSourceConst(reexport_for_generated_1.global.context, this.peer));
    }
    get specifiersConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ExportNamedDeclarationSpecifiersConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ExportNamedDeclaration = ExportNamedDeclaration;
function isExportNamedDeclaration(node) {
    return node instanceof ExportNamedDeclaration;
}
exports.isExportNamedDeclaration = isExportNamedDeclaration;
if (!reexport_for_generated_1.nodeByType.has(28)) {
    reexport_for_generated_1.nodeByType.set(28, ExportNamedDeclaration);
}
//# sourceMappingURL=ExportNamedDeclaration.js.map