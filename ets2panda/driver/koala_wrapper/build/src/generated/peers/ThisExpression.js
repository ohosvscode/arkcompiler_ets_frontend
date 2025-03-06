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
exports.isThisExpression = exports.ThisExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ThisExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 143);
        super(pointer);
        console.warn("Warning: stub node ThisExpression");
    }
    static createThisExpression() {
        return new ThisExpression(reexport_for_generated_1.global.generatedEs2panda._CreateThisExpression(reexport_for_generated_1.global.context));
    }
    static updateThisExpression(original) {
        return new ThisExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateThisExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
}
exports.ThisExpression = ThisExpression;
function isThisExpression(node) {
    return node instanceof ThisExpression;
}
exports.isThisExpression = isThisExpression;
if (!reexport_for_generated_1.nodeByType.has(143)) {
    reexport_for_generated_1.nodeByType.set(143, ThisExpression);
}
//# sourceMappingURL=ThisExpression.js.map