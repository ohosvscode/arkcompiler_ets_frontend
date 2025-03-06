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
exports.isETSModule = exports.ETSModule = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const BlockStatement_1 = require("./BlockStatement");
class ETSModule extends BlockStatement_1.BlockStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 81);
        super(pointer);
        console.warn("Warning: stub node ETSModule");
    }
    get ident() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSModuleIdent(reexport_for_generated_1.global.context, this.peer));
    }
    get identConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSModuleIdentConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isETSScriptConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSModuleIsETSScriptConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isNamespaceConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSModuleIsNamespaceConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isNamespaceChainLastNodeConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ETSModuleIsNamespaceChainLastNodeConst(reexport_for_generated_1.global.context, this.peer);
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSModuleAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ETSModuleAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSModule = ETSModule;
function isETSModule(node) {
    return node instanceof ETSModule;
}
exports.isETSModule = isETSModule;
if (!reexport_for_generated_1.nodeByType.has(81)) {
    reexport_for_generated_1.nodeByType.set(81, ETSModule);
}
//# sourceMappingURL=ETSModule.js.map