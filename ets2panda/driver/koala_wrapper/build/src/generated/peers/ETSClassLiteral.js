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
exports.isETSClassLiteral = exports.ETSClassLiteral = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ETSClassLiteral extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 70);
        super(pointer);
        console.warn("Warning: stub node ETSClassLiteral");
    }
    static createETSClassLiteral(expr) {
        return new ETSClassLiteral(reexport_for_generated_1.global.generatedEs2panda._CreateETSClassLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr)));
    }
    static updateETSClassLiteral(original, expr) {
        return new ETSClassLiteral(reexport_for_generated_1.global.generatedEs2panda._UpdateETSClassLiteral(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr)));
    }
    get exprConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ETSClassLiteralExprConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ETSClassLiteral = ETSClassLiteral;
function isETSClassLiteral(node) {
    return node instanceof ETSClassLiteral;
}
exports.isETSClassLiteral = isETSClassLiteral;
if (!reexport_for_generated_1.nodeByType.has(70)) {
    reexport_for_generated_1.nodeByType.set(70, ETSClassLiteral);
}
//# sourceMappingURL=ETSClassLiteral.js.map