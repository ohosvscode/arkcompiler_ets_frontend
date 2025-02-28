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
exports.isFunctionDeclaration = exports.FunctionDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class FunctionDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 34);
        super(pointer);
        console.warn("Warning: stub node FunctionDeclaration");
    }
    static createFunctionDeclaration(func, annotations, annotationsLen, isAnonymous) {
        return new FunctionDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateFunctionDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(func), (0, reexport_for_generated_1.passNodeArray)(annotations), annotationsLen, isAnonymous));
    }
    static updateFunctionDeclaration(original, func, annotations, annotationsLen, isAnonymous) {
        return new FunctionDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateFunctionDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(func), (0, reexport_for_generated_1.passNodeArray)(annotations), annotationsLen, isAnonymous));
    }
    static create1FunctionDeclaration(func, isAnonymous) {
        return new FunctionDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateFunctionDeclaration1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(func), isAnonymous));
    }
    static update1FunctionDeclaration(original, func, isAnonymous) {
        return new FunctionDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateFunctionDeclaration1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(func), isAnonymous));
    }
    get function() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._FunctionDeclarationFunction(reexport_for_generated_1.global.context, this.peer));
    }
    get isAnonymousConst() {
        return reexport_for_generated_1.global.generatedEs2panda._FunctionDeclarationIsAnonymousConst(reexport_for_generated_1.global.context, this.peer);
    }
    get functionConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._FunctionDeclarationFunctionConst(reexport_for_generated_1.global.context, this.peer));
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._FunctionDeclarationAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._FunctionDeclarationAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.FunctionDeclaration = FunctionDeclaration;
function isFunctionDeclaration(node) {
    return node instanceof FunctionDeclaration;
}
exports.isFunctionDeclaration = isFunctionDeclaration;
if (!reexport_for_generated_1.nodeByType.has(34)) {
    reexport_for_generated_1.nodeByType.set(34, FunctionDeclaration);
}
//# sourceMappingURL=FunctionDeclaration.js.map