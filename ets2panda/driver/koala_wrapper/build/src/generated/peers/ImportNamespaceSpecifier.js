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
exports.isImportNamespaceSpecifier = exports.ImportNamespaceSpecifier = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ImportNamespaceSpecifier extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 42);
        super(pointer);
        console.warn("Warning: stub node ImportNamespaceSpecifier");
    }
    static createImportNamespaceSpecifier(local) {
        return new ImportNamespaceSpecifier(reexport_for_generated_1.global.generatedEs2panda._CreateImportNamespaceSpecifier(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(local)));
    }
    static updateImportNamespaceSpecifier(original, local) {
        return new ImportNamespaceSpecifier(reexport_for_generated_1.global.generatedEs2panda._UpdateImportNamespaceSpecifier(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(local)));
    }
    get local() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportNamespaceSpecifierLocal(reexport_for_generated_1.global.context, this.peer));
    }
    get localConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportNamespaceSpecifierLocalConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ImportNamespaceSpecifier = ImportNamespaceSpecifier;
function isImportNamespaceSpecifier(node) {
    return node instanceof ImportNamespaceSpecifier;
}
exports.isImportNamespaceSpecifier = isImportNamespaceSpecifier;
if (!reexport_for_generated_1.nodeByType.has(42)) {
    reexport_for_generated_1.nodeByType.set(42, ImportNamespaceSpecifier);
}
//# sourceMappingURL=ImportNamespaceSpecifier.js.map