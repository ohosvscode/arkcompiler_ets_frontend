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
exports.isETSPackageDeclaration = exports.ETSPackageDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ETSPackageDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 69);
        super(pointer);
        console.warn("Warning: stub node ETSPackageDeclaration");
    }
    static createETSPackageDeclaration(name) {
        return new ETSPackageDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateETSPackageDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(name)));
    }
    static updateETSPackageDeclaration(original, name) {
        return new ETSPackageDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateETSPackageDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(name)));
    }
}
exports.ETSPackageDeclaration = ETSPackageDeclaration;
function isETSPackageDeclaration(node) {
    return node instanceof ETSPackageDeclaration;
}
exports.isETSPackageDeclaration = isETSPackageDeclaration;
if (!reexport_for_generated_1.nodeByType.has(69)) {
    reexport_for_generated_1.nodeByType.set(69, ETSPackageDeclaration);
}
//# sourceMappingURL=ETSPackageDeclaration.js.map