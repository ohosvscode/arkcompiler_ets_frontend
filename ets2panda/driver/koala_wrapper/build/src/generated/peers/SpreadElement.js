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
exports.isSpreadElement = exports.SpreadElement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const AnnotatedExpression_1 = require("./AnnotatedExpression");
class SpreadElement extends AnnotatedExpression_1.AnnotatedExpression {
    constructor(pointer) {
        super(pointer);
        console.warn("Warning: stub node SpreadElement");
    }
    get argumentConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._SpreadElementArgumentConst(reexport_for_generated_1.global.context, this.peer));
    }
    get argument() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._SpreadElementArgument(reexport_for_generated_1.global.context, this.peer));
    }
    get isOptionalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._SpreadElementIsOptionalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get decoratorsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._SpreadElementDecoratorsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._SpreadElementTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.SpreadElement = SpreadElement;
function isSpreadElement(node) {
    return node instanceof SpreadElement;
}
exports.isSpreadElement = isSpreadElement;
//# sourceMappingURL=SpreadElement.js.map