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
exports.isTSImportEqualsDeclaration = exports.TSImportEqualsDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class TSImportEqualsDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 123);
        super(pointer);
        console.warn("Warning: stub node TSImportEqualsDeclaration");
    }
    static createTSImportEqualsDeclaration(id, moduleReference, isExport) {
        return new TSImportEqualsDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateTSImportEqualsDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(id), (0, reexport_for_generated_1.passNode)(moduleReference), isExport));
    }
    static updateTSImportEqualsDeclaration(original, id, moduleReference, isExport) {
        return new TSImportEqualsDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateTSImportEqualsDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(id), (0, reexport_for_generated_1.passNode)(moduleReference), isExport));
    }
    get idConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSImportEqualsDeclarationIdConst(reexport_for_generated_1.global.context, this.peer));
    }
    get moduleReferenceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSImportEqualsDeclarationModuleReferenceConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isExportConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSImportEqualsDeclarationIsExportConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSImportEqualsDeclaration = TSImportEqualsDeclaration;
function isTSImportEqualsDeclaration(node) {
    return node instanceof TSImportEqualsDeclaration;
}
exports.isTSImportEqualsDeclaration = isTSImportEqualsDeclaration;
if (!reexport_for_generated_1.nodeByType.has(123)) {
    reexport_for_generated_1.nodeByType.set(123, TSImportEqualsDeclaration);
}
//# sourceMappingURL=TSImportEqualsDeclaration.js.map