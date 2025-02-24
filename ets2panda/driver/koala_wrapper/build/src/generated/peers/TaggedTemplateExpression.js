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
exports.isTaggedTemplateExpression = exports.TaggedTemplateExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TaggedTemplateExpression extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 140);
        super(pointer);
        console.warn("Warning: stub node TaggedTemplateExpression");
    }
    static createTaggedTemplateExpression(tag, quasi, typeParams) {
        return new TaggedTemplateExpression(reexport_for_generated_1.global.generatedEs2panda._CreateTaggedTemplateExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(tag), (0, reexport_for_generated_1.passNode)(quasi), (0, reexport_for_generated_1.passNode)(typeParams)));
    }
    static updateTaggedTemplateExpression(original, tag, quasi, typeParams) {
        return new TaggedTemplateExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateTaggedTemplateExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(tag), (0, reexport_for_generated_1.passNode)(quasi), (0, reexport_for_generated_1.passNode)(typeParams)));
    }
    get tagConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TaggedTemplateExpressionTagConst(reexport_for_generated_1.global.context, this.peer));
    }
    get quasiConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TaggedTemplateExpressionQuasiConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TaggedTemplateExpressionTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TaggedTemplateExpression = TaggedTemplateExpression;
function isTaggedTemplateExpression(node) {
    return node instanceof TaggedTemplateExpression;
}
exports.isTaggedTemplateExpression = isTaggedTemplateExpression;
if (!reexport_for_generated_1.nodeByType.has(140)) {
    reexport_for_generated_1.nodeByType.set(140, TaggedTemplateExpression);
}
//# sourceMappingURL=TaggedTemplateExpression.js.map