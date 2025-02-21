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
exports.isTemplateElement = exports.TemplateElement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TemplateElement extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 141);
        super(pointer);
        console.warn("Warning: stub node TemplateElement");
    }
    static createTemplateElement() {
        return new TemplateElement(reexport_for_generated_1.global.generatedEs2panda._CreateTemplateElement(reexport_for_generated_1.global.context));
    }
    static updateTemplateElement(original) {
        return new TemplateElement(reexport_for_generated_1.global.generatedEs2panda._UpdateTemplateElement(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original)));
    }
    static create1TemplateElement(raw, cooked) {
        return new TemplateElement(reexport_for_generated_1.global.generatedEs2panda._CreateTemplateElement1(reexport_for_generated_1.global.context, raw, cooked));
    }
    static update1TemplateElement(original, raw, cooked) {
        return new TemplateElement(reexport_for_generated_1.global.generatedEs2panda._UpdateTemplateElement1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), raw, cooked));
    }
    get rawConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TemplateElementRawConst(reexport_for_generated_1.global.context, this.peer);
    }
    get cookedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TemplateElementCookedConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TemplateElement = TemplateElement;
function isTemplateElement(node) {
    return node instanceof TemplateElement;
}
exports.isTemplateElement = isTemplateElement;
if (!reexport_for_generated_1.nodeByType.has(141)) {
    reexport_for_generated_1.nodeByType.set(141, TemplateElement);
}
//# sourceMappingURL=TemplateElement.js.map