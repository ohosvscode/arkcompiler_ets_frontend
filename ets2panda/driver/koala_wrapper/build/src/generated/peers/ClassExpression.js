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
exports.isClassExpression = exports.ClassExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ClassExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 16);
        super(pointer);
        console.warn("Warning: stub node ClassExpression");
    }
    static createClassExpression(def) {
        return new ClassExpression(reexport_for_generated_1.global.generatedEs2panda._CreateClassExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(def)));
    }
    static updateClassExpression(original, def) {
        return new ClassExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateClassExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(def)));
    }
    get definitionConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassExpressionDefinitionConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ClassExpression = ClassExpression;
function isClassExpression(node) {
    return node instanceof ClassExpression;
}
exports.isClassExpression = isClassExpression;
if (!reexport_for_generated_1.nodeByType.has(16)) {
    reexport_for_generated_1.nodeByType.set(16, ClassExpression);
}
//# sourceMappingURL=ClassExpression.js.map