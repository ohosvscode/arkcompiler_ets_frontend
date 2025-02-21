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
exports.isExportAllDeclaration = exports.ExportAllDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ExportAllDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 26);
        super(pointer);
        console.warn("Warning: stub node ExportAllDeclaration");
    }
    static createExportAllDeclaration(source, exported) {
        return new ExportAllDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateExportAllDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(source), (0, reexport_for_generated_1.passNode)(exported)));
    }
    static updateExportAllDeclaration(original, source, exported) {
        return new ExportAllDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateExportAllDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(source), (0, reexport_for_generated_1.passNode)(exported)));
    }
    get sourceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ExportAllDeclarationSourceConst(reexport_for_generated_1.global.context, this.peer));
    }
    get exportedConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ExportAllDeclarationExportedConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ExportAllDeclaration = ExportAllDeclaration;
function isExportAllDeclaration(node) {
    return node instanceof ExportAllDeclaration;
}
exports.isExportAllDeclaration = isExportAllDeclaration;
if (!reexport_for_generated_1.nodeByType.has(26)) {
    reexport_for_generated_1.nodeByType.set(26, ExportAllDeclaration);
}
//# sourceMappingURL=ExportAllDeclaration.js.map