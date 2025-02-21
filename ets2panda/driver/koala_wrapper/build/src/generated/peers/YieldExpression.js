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
exports.isYieldExpression = exports.YieldExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class YieldExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 152);
        super(pointer);
        console.warn("Warning: stub node YieldExpression");
    }
    static createYieldExpression(argument, isDelegate) {
        return new YieldExpression(reexport_for_generated_1.global.generatedEs2panda._CreateYieldExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(argument), isDelegate));
    }
    static updateYieldExpression(original, argument, isDelegate) {
        return new YieldExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateYieldExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(argument), isDelegate));
    }
    get hasDelegateConst() {
        return reexport_for_generated_1.global.generatedEs2panda._YieldExpressionHasDelegateConst(reexport_for_generated_1.global.context, this.peer);
    }
    get argumentConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._YieldExpressionArgumentConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.YieldExpression = YieldExpression;
function isYieldExpression(node) {
    return node instanceof YieldExpression;
}
exports.isYieldExpression = isYieldExpression;
if (!reexport_for_generated_1.nodeByType.has(152)) {
    reexport_for_generated_1.nodeByType.set(152, YieldExpression);
}
//# sourceMappingURL=YieldExpression.js.map