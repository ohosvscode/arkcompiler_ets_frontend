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
exports.isSuperExpression = exports.SuperExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class SuperExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 82);
        super(pointer);
        console.warn("Warning: stub node SuperExpression");
    }
    static createSuperExpression() {
        return new SuperExpression(reexport_for_generated_1.global.generatedEs2panda._CreateSuperExpression(reexport_for_generated_1.global.context));
    }
    static updateSuperExpression(original) {
        return new SuperExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateSuperExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.SuperExpression = SuperExpression;
function isSuperExpression(node) {
    return node instanceof SuperExpression;
}
exports.isSuperExpression = isSuperExpression;
if (!reexport_for_generated_1.nodeByType.has(82)) {
    reexport_for_generated_1.nodeByType.set(82, SuperExpression);
}
//# sourceMappingURL=SuperExpression.js.map