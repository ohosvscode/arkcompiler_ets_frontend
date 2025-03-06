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
exports.isImportDefaultSpecifier = exports.ImportDefaultSpecifier = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ImportDefaultSpecifier extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 41);
        super(pointer);
        console.warn("Warning: stub node ImportDefaultSpecifier");
    }
    static createImportDefaultSpecifier(local) {
        return new ImportDefaultSpecifier(reexport_for_generated_1.global.generatedEs2panda._CreateImportDefaultSpecifier(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(local)));
    }
    static updateImportDefaultSpecifier(original, local) {
        return new ImportDefaultSpecifier(reexport_for_generated_1.global.generatedEs2panda._UpdateImportDefaultSpecifier(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(local)));
    }
    get localConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportDefaultSpecifierLocalConst(reexport_for_generated_1.global.context, this.peer));
    }
    get local() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportDefaultSpecifierLocal(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ImportDefaultSpecifier = ImportDefaultSpecifier;
function isImportDefaultSpecifier(node) {
    return node instanceof ImportDefaultSpecifier;
}
exports.isImportDefaultSpecifier = isImportDefaultSpecifier;
if (!reexport_for_generated_1.nodeByType.has(41)) {
    reexport_for_generated_1.nodeByType.set(41, ImportDefaultSpecifier);
}
//# sourceMappingURL=ImportDefaultSpecifier.js.map