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
exports.isTSClassImplements = exports.TSClassImplements = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TSClassImplements extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 138);
        super(pointer);
        console.warn("Warning: stub node TSClassImplements");
    }
    static createTSClassImplements(expression, typeParameters) {
        return new TSClassImplements(reexport_for_generated_1.global.generatedEs2panda._CreateTSClassImplements(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expression), (0, reexport_for_generated_1.passNode)(typeParameters)));
    }
    static updateTSClassImplements(original, expression, typeParameters) {
        return new TSClassImplements(reexport_for_generated_1.global.generatedEs2panda._UpdateTSClassImplements(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expression), (0, reexport_for_generated_1.passNode)(typeParameters)));
    }
    static create1TSClassImplements(expression) {
        return new TSClassImplements(reexport_for_generated_1.global.generatedEs2panda._CreateTSClassImplements1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expression)));
    }
    static update1TSClassImplements(original, expression) {
        return new TSClassImplements(reexport_for_generated_1.global.generatedEs2panda._UpdateTSClassImplements1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expression)));
    }
    get expr() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSClassImplementsExpr(reexport_for_generated_1.global.context, this.peer));
    }
    get exprConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSClassImplementsExprConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParametersConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSClassImplementsTypeParametersConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSClassImplements = TSClassImplements;
function isTSClassImplements(node) {
    return node instanceof TSClassImplements;
}
exports.isTSClassImplements = isTSClassImplements;
if (!reexport_for_generated_1.nodeByType.has(138)) {
    reexport_for_generated_1.nodeByType.set(138, TSClassImplements);
}
//# sourceMappingURL=TSClassImplements.js.map