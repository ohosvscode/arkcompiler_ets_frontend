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
exports.isLiteral = exports.Literal = void 0;
const Expression_1 = require("./Expression");
class Literal extends Expression_1.Expression {
    constructor(pointer) {
        super(pointer);
        console.warn("Warning: stub node Literal");
    }
}
exports.Literal = Literal;
function isLiteral(node) {
    return node instanceof Literal;
}
exports.isLiteral = isLiteral;
//# sourceMappingURL=Literal.js.map