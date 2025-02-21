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
exports.isETSImportDeclaration = exports.ETSImportDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const ImportDeclaration_1 = require("./ImportDeclaration");
class ETSImportDeclaration extends ImportDeclaration_1.ImportDeclaration {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 78);
        super(pointer);
        console.warn("Warning: stub node ETSImportDeclaration");
    }
    get hasDeclConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSImportDeclarationHasDeclConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isPureDynamicConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSImportDeclarationIsPureDynamicConst(reexport_for_generated_1.global.context, this.peer);
    }
    get assemblerName() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSImportDeclarationAssemblerName(reexport_for_generated_1.global.context, this.peer);
    }
    get assemblerNameConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSImportDeclarationAssemblerNameConst(reexport_for_generated_1.global.context, this.peer);
    }
    get sourceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSImportDeclarationSourceConst(reexport_for_generated_1.global.context, this.peer));
    }
    get resolvedSource() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSImportDeclarationResolvedSource(reexport_for_generated_1.global.context, this.peer));
    }
    get resolvedSourceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSImportDeclarationResolvedSourceConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSImportDeclaration = ETSImportDeclaration;
function isETSImportDeclaration(node) {
    return node instanceof ETSImportDeclaration;
}
exports.isETSImportDeclaration = isETSImportDeclaration;
if (!reexport_for_generated_1.nodeByType.has(78)) {
    reexport_for_generated_1.nodeByType.set(78, ETSImportDeclaration);
}
//# sourceMappingURL=ETSImportDeclaration.js.map