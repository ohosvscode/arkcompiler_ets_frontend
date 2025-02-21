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
exports.isTypeofExpression = exports.TypeofExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TypeofExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 144);
        super(pointer);
        console.warn("Warning: stub node TypeofExpression");
    }
    static createTypeofExpression(argument) {
        return new TypeofExpression(reexport_for_generated_1.global.generatedEs2panda._CreateTypeofExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(argument)));
    }
    static updateTypeofExpression(original, argument) {
        return new TypeofExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateTypeofExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(argument)));
    }
    get argumentConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TypeofExpressionArgumentConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TypeofExpression = TypeofExpression;
function isTypeofExpression(node) {
    return node instanceof TypeofExpression;
}
exports.isTypeofExpression = isTypeofExpression;
if (!reexport_for_generated_1.nodeByType.has(144)) {
    reexport_for_generated_1.nodeByType.set(144, TypeofExpression);
}
//# sourceMappingURL=TypeofExpression.js.map