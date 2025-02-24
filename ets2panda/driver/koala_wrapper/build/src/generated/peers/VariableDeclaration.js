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
exports.isVariableDeclaration = exports.VariableDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class VariableDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 149);
        super(pointer);
        console.warn("Warning: stub node VariableDeclaration");
    }
    static createVariableDeclaration(kind, declarators, declaratorsLen) {
        return new VariableDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateVariableDeclaration(reexport_for_generated_1.global.context, kind, (0, reexport_for_generated_1.passNodeArray)(declarators), declaratorsLen));
    }
    static updateVariableDeclaration(original, kind, declarators, declaratorsLen) {
        return new VariableDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateVariableDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), kind, (0, reexport_for_generated_1.passNodeArray)(declarators), declaratorsLen));
    }
    get declaratorsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._VariableDeclarationDeclaratorsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get kindConst() {
        return reexport_for_generated_1.global.generatedEs2panda._VariableDeclarationKindConst(reexport_for_generated_1.global.context, this.peer);
    }
    get decoratorsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._VariableDeclarationDecoratorsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._VariableDeclarationAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._VariableDeclarationAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.VariableDeclaration = VariableDeclaration;
function isVariableDeclaration(node) {
    return node instanceof VariableDeclaration;
}
exports.isVariableDeclaration = isVariableDeclaration;
if (!reexport_for_generated_1.nodeByType.has(149)) {
    reexport_for_generated_1.nodeByType.set(149, VariableDeclaration);
}
//# sourceMappingURL=VariableDeclaration.js.map