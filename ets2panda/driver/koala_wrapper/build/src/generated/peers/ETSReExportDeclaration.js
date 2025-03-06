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
exports.isETSReExportDeclaration = exports.ETSReExportDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ETSReExportDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 57);
        super(pointer);
        console.warn("Warning: stub node ETSReExportDeclaration");
    }
    get getETSImportDeclarationsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSReExportDeclarationGetETSImportDeclarationsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get getETSImportDeclarations() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSReExportDeclarationGetETSImportDeclarations(reexport_for_generated_1.global.context, this.peer));
    }
    get getProgramPathConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSReExportDeclarationGetProgramPathConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.ETSReExportDeclaration = ETSReExportDeclaration;
function isETSReExportDeclaration(node) {
    return node instanceof ETSReExportDeclaration;
}
exports.isETSReExportDeclaration = isETSReExportDeclaration;
if (!reexport_for_generated_1.nodeByType.has(57)) {
    reexport_for_generated_1.nodeByType.set(57, ETSReExportDeclaration);
}
//# sourceMappingURL=ETSReExportDeclaration.js.map