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
exports.isTSModuleDeclaration = exports.TSModuleDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class TSModuleDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 122);
        super(pointer);
        console.warn("Warning: stub node TSModuleDeclaration");
    }
    get nameConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSModuleDeclarationNameConst(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSModuleDeclarationBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get globalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSModuleDeclarationGlobalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isExternalOrAmbientConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSModuleDeclarationIsExternalOrAmbientConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSModuleDeclaration = TSModuleDeclaration;
function isTSModuleDeclaration(node) {
    return node instanceof TSModuleDeclaration;
}
exports.isTSModuleDeclaration = isTSModuleDeclaration;
if (!reexport_for_generated_1.nodeByType.has(122)) {
    reexport_for_generated_1.nodeByType.set(122, TSModuleDeclaration);
}
//# sourceMappingURL=TSModuleDeclaration.js.map