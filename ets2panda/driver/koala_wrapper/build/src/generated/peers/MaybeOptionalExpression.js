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
exports.isMaybeOptionalExpression = exports.MaybeOptionalExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class MaybeOptionalExpression extends Expression_1.Expression {
    constructor(pointer) {
        super(pointer);
        console.warn("Warning: stub node MaybeOptionalExpression");
    }
    get isOptionalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._MaybeOptionalExpressionIsOptionalConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.MaybeOptionalExpression = MaybeOptionalExpression;
function isMaybeOptionalExpression(node) {
    return node instanceof MaybeOptionalExpression;
}
exports.isMaybeOptionalExpression = isMaybeOptionalExpression;
//# sourceMappingURL=MaybeOptionalExpression.js.map