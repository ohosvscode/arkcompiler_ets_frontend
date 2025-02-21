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
exports.isAnnotationDeclaration = exports.AnnotationDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class AnnotationDeclaration extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 1);
        super(pointer);
        console.warn("Warning: stub node AnnotationDeclaration");
    }
    static createAnnotationDeclaration(expr) {
        return new AnnotationDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateAnnotationDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr)));
    }
    static updateAnnotationDeclaration(original, expr) {
        return new AnnotationDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateAnnotationDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr)));
    }
    static create1AnnotationDeclaration(expr, properties, propertiesLen) {
        return new AnnotationDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateAnnotationDeclaration1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr), (0, reexport_for_generated_1.passNodeArray)(properties), propertiesLen));
    }
    static update1AnnotationDeclaration(original, expr, properties, propertiesLen) {
        return new AnnotationDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateAnnotationDeclaration1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr), (0, reexport_for_generated_1.passNodeArray)(properties), propertiesLen));
    }
    get internalNameConst() {
        return reexport_for_generated_1.global.generatedEs2panda._AnnotationDeclarationInternalNameConst(reexport_for_generated_1.global.context, this.peer);
    }
    get exprConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AnnotationDeclarationExprConst(reexport_for_generated_1.global.context, this.peer));
    }
    get expr() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AnnotationDeclarationExpr(reexport_for_generated_1.global.context, this.peer));
    }
    get properties() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._AnnotationDeclarationProperties(reexport_for_generated_1.global.context, this.peer));
    }
    get propertiesConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._AnnotationDeclarationPropertiesConst(reexport_for_generated_1.global.context, this.peer));
    }
    get propertiesPtrConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._AnnotationDeclarationPropertiesPtrConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.AnnotationDeclaration = AnnotationDeclaration;
function isAnnotationDeclaration(node) {
    return node instanceof AnnotationDeclaration;
}
exports.isAnnotationDeclaration = isAnnotationDeclaration;
if (!reexport_for_generated_1.nodeByType.has(1)) {
    reexport_for_generated_1.nodeByType.set(1, AnnotationDeclaration);
}
//# sourceMappingURL=AnnotationDeclaration.js.map