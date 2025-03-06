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
exports.isImportSpecifier = exports.ImportSpecifier = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ImportSpecifier extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 43);
        super(pointer);
        console.warn("Warning: stub node ImportSpecifier");
    }
    static createImportSpecifier(imported, local) {
        return new ImportSpecifier(reexport_for_generated_1.global.generatedEs2panda._CreateImportSpecifier(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(imported), (0, reexport_for_generated_1.passNode)(local)));
    }
    static updateImportSpecifier(original, imported, local) {
        return new ImportSpecifier(reexport_for_generated_1.global.generatedEs2panda._UpdateImportSpecifier(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(imported), (0, reexport_for_generated_1.passNode)(local)));
    }
    get imported() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportSpecifierImported(reexport_for_generated_1.global.context, this.peer));
    }
    get importedConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportSpecifierImportedConst(reexport_for_generated_1.global.context, this.peer));
    }
    get local() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportSpecifierLocal(reexport_for_generated_1.global.context, this.peer));
    }
    get localConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportSpecifierLocalConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ImportSpecifier = ImportSpecifier;
function isImportSpecifier(node) {
    return node instanceof ImportSpecifier;
}
exports.isImportSpecifier = isImportSpecifier;
if (!reexport_for_generated_1.nodeByType.has(43)) {
    reexport_for_generated_1.nodeByType.set(43, ImportSpecifier);
}
//# sourceMappingURL=ImportSpecifier.js.map