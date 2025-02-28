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
exports.isClassDeclaration = exports.ClassDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class ClassDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 15);
        super(pointer);
        console.warn("Warning: stub node ClassDeclaration");
    }
    static createClassDeclaration(def) {
        return new ClassDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateClassDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(def)));
    }
    static updateClassDeclaration(original, def) {
        return new ClassDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateClassDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(def)));
    }
    get definition() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDeclarationDefinition(reexport_for_generated_1.global.context, this.peer));
    }
    get definitionConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassDeclarationDefinitionConst(reexport_for_generated_1.global.context, this.peer));
    }
    get decoratorsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassDeclarationDecoratorsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ClassDeclaration = ClassDeclaration;
function isClassDeclaration(node) {
    return node instanceof ClassDeclaration;
}
exports.isClassDeclaration = isClassDeclaration;
if (!reexport_for_generated_1.nodeByType.has(15)) {
    reexport_for_generated_1.nodeByType.set(15, ClassDeclaration);
}
//# sourceMappingURL=ClassDeclaration.js.map