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
exports.isImportExpression = exports.ImportExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class ImportExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 40);
        super(pointer);
        console.warn("Warning: stub node ImportExpression");
    }
    static createImportExpression(source) {
        return new ImportExpression(reexport_for_generated_1.global.generatedEs2panda._CreateImportExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(source)));
    }
    static updateImportExpression(original, source) {
        return new ImportExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateImportExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(source)));
    }
    get source() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportExpressionSource(reexport_for_generated_1.global.context, this.peer));
    }
    get sourceConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ImportExpressionSourceConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ImportExpression = ImportExpression;
function isImportExpression(node) {
    return node instanceof ImportExpression;
}
exports.isImportExpression = isImportExpression;
if (!reexport_for_generated_1.nodeByType.has(40)) {
    reexport_for_generated_1.nodeByType.set(40, ImportExpression);
}
//# sourceMappingURL=ImportExpression.js.map