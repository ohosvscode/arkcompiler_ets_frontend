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
exports.isAnnotationUsage = exports.AnnotationUsage = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class AnnotationUsage extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 2);
        super(pointer);
        console.warn("Warning: stub node AnnotationUsage");
    }
    static createAnnotationUsage(expr) {
        return new AnnotationUsage(reexport_for_generated_1.global.generatedEs2panda._CreateAnnotationUsageIr(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr)));
    }
    static updateAnnotationUsage(original, expr) {
        return new AnnotationUsage(reexport_for_generated_1.global.generatedEs2panda._UpdateAnnotationUsageIr(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr)));
    }
    static create1AnnotationUsage(expr, properties, propertiesLen) {
        return new AnnotationUsage(reexport_for_generated_1.global.generatedEs2panda._CreateAnnotationUsageIr1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(expr), (0, reexport_for_generated_1.passNodeArray)(properties), propertiesLen));
    }
    static update1AnnotationUsage(original, expr, properties, propertiesLen) {
        return new AnnotationUsage(reexport_for_generated_1.global.generatedEs2panda._UpdateAnnotationUsageIr1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(expr), (0, reexport_for_generated_1.passNodeArray)(properties), propertiesLen));
    }
    get expr() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AnnotationUsageIrExpr(reexport_for_generated_1.global.context, this.peer));
    }
    get properties() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._AnnotationUsageIrProperties(reexport_for_generated_1.global.context, this.peer));
    }
    get propertiesConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._AnnotationUsageIrPropertiesConst(reexport_for_generated_1.global.context, this.peer));
    }
    get propertiesPtrConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._AnnotationUsageIrPropertiesPtrConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.AnnotationUsage = AnnotationUsage;
function isAnnotationUsage(node) {
    return node instanceof AnnotationUsage;
}
exports.isAnnotationUsage = isAnnotationUsage;
if (!reexport_for_generated_1.nodeByType.has(2)) {
    reexport_for_generated_1.nodeByType.set(2, AnnotationUsage);
}
//# sourceMappingURL=AnnotationUsage.js.map