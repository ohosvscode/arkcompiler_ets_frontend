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
exports.isTSParameterProperty = exports.TSParameterProperty = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TSParameterProperty extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 121);
        super(pointer);
        console.warn("Warning: stub node TSParameterProperty");
    }
    static createTSParameterProperty(accessibility, parameter, readonly_arg, isStatic, isExport) {
        return new TSParameterProperty(reexport_for_generated_1.global.generatedEs2panda._CreateTSParameterProperty(reexport_for_generated_1.global.context, accessibility, (0, reexport_for_generated_1.passNode)(parameter), readonly_arg, isStatic, isExport));
    }
    static updateTSParameterProperty(original, accessibility, parameter, readonly_arg, isStatic, isExport) {
        return new TSParameterProperty(reexport_for_generated_1.global.generatedEs2panda._UpdateTSParameterProperty(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), accessibility, (0, reexport_for_generated_1.passNode)(parameter), readonly_arg, isStatic, isExport));
    }
    get accessibilityConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSParameterPropertyAccessibilityConst(reexport_for_generated_1.global.context, this.peer);
    }
    get readonlyConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSParameterPropertyReadonlyConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isStaticConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSParameterPropertyIsStaticConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isExportConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSParameterPropertyIsExportConst(reexport_for_generated_1.global.context, this.peer);
    }
    get parameterConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSParameterPropertyParameterConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSParameterProperty = TSParameterProperty;
function isTSParameterProperty(node) {
    return node instanceof TSParameterProperty;
}
exports.isTSParameterProperty = isTSParameterProperty;
if (!reexport_for_generated_1.nodeByType.has(121)) {
    reexport_for_generated_1.nodeByType.set(121, TSParameterProperty);
}
//# sourceMappingURL=TSParameterProperty.js.map