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
exports.isImportDeclaration = exports.ImportDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ImportDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 39);
        super(pointer);
        console.warn("Warning: stub node ImportDeclaration");
    }
    static createImportDeclaration(source, specifiers, specifiersLen, importKind) {
        return new ImportDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateImportDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(source), (0, reexport_for_generated_1.passNodeArray)(specifiers), specifiersLen, importKind));
    }
    static updateImportDeclaration(original, source, specifiers, specifiersLen, importKind) {
        return new ImportDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateImportDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(source), (0, reexport_for_generated_1.passNodeArray)(specifiers), specifiersLen, importKind));
    }
    get sourceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportDeclarationSourceConst(reexport_for_generated_1.global.context, this.peer));
    }
    get source() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportDeclarationSource(reexport_for_generated_1.global.context, this.peer));
    }
    get specifiersConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ImportDeclarationSpecifiersConst(reexport_for_generated_1.global.context, this.peer));
    }
    get specifiers() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ImportDeclarationSpecifiers(reexport_for_generated_1.global.context, this.peer));
    }
    get isTypeKindConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ImportDeclarationIsTypeKindConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.ImportDeclaration = ImportDeclaration;
function isImportDeclaration(node) {
    return node instanceof ImportDeclaration;
}
exports.isImportDeclaration = isImportDeclaration;
if (!reexport_for_generated_1.nodeByType.has(39)) {
    reexport_for_generated_1.nodeByType.set(39, ImportDeclaration);
}
//# sourceMappingURL=ImportDeclaration.js.map