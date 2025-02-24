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
exports.isExportDefaultDeclaration = exports.ExportDefaultDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ExportDefaultDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 27);
        super(pointer);
        console.warn("Warning: stub node ExportDefaultDeclaration");
    }
    static createExportDefaultDeclaration(decl, exportEquals) {
        return new ExportDefaultDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateExportDefaultDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(decl), exportEquals));
    }
    static updateExportDefaultDeclaration(original, decl, exportEquals) {
        return new ExportDefaultDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateExportDefaultDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(decl), exportEquals));
    }
    get decl() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ExportDefaultDeclarationDecl(reexport_for_generated_1.global.context, this.peer));
    }
    get declConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ExportDefaultDeclarationDeclConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isExportEqualsConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ExportDefaultDeclarationIsExportEqualsConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.ExportDefaultDeclaration = ExportDefaultDeclaration;
function isExportDefaultDeclaration(node) {
    return node instanceof ExportDefaultDeclaration;
}
exports.isExportDefaultDeclaration = isExportDefaultDeclaration;
if (!reexport_for_generated_1.nodeByType.has(27)) {
    reexport_for_generated_1.nodeByType.set(27, ExportDefaultDeclaration);
}
//# sourceMappingURL=ExportDefaultDeclaration.js.map