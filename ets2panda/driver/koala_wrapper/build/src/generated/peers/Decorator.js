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
exports.isDecorator = exports.Decorator = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class Decorator extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 22);
        super(pointer);
        console.warn("Warning: stub node Decorator");
    }
    static createDecorator(expr) {
        return new Decorator(reexport_for_generated_1.global.generatedEs2panda._CreateDecorator(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr)));
    }
    static updateDecorator(original, expr) {
        return new Decorator(reexport_for_generated_1.global.generatedEs2panda._UpdateDecorator(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr)));
    }
    get exprConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._DecoratorExprConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.Decorator = Decorator;
function isDecorator(node) {
    return node instanceof Decorator;
}
exports.isDecorator = isDecorator;
if (!reexport_for_generated_1.nodeByType.has(22)) {
    reexport_for_generated_1.nodeByType.set(22, Decorator);
}
//# sourceMappingURL=Decorator.js.map