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
exports.isMemberExpression = exports.MemberExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const MaybeOptionalExpression_1 = require("./MaybeOptionalExpression");
class MemberExpression extends MaybeOptionalExpression_1.MaybeOptionalExpression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 45);
        super(pointer);
        console.warn("Warning: stub node MemberExpression");
    }
    static createMemberExpression(object_arg, property, kind, computed, optional_arg) {
        return new MemberExpression(reexport_for_generated_1.global.generatedEs2panda._CreateMemberExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(object_arg), (0, reexport_for_generated_1.passNode)(property), kind, computed, optional_arg));
    }
    static updateMemberExpression(original, object_arg, property, kind, computed, optional_arg) {
        return new MemberExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateMemberExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(object_arg), (0, reexport_for_generated_1.passNode)(property), kind, computed, optional_arg));
    }
    get object() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._MemberExpressionObject(reexport_for_generated_1.global.context, this.peer));
    }
    get objectConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._MemberExpressionObjectConst(reexport_for_generated_1.global.context, this.peer));
    }
    get property() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._MemberExpressionProperty(reexport_for_generated_1.global.context, this.peer));
    }
    get propertyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._MemberExpressionPropertyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isComputedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._MemberExpressionIsComputedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get kindConst() {
        return reexport_for_generated_1.global.generatedEs2panda._MemberExpressionKindConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isIgnoreBoxConst() {
        return reexport_for_generated_1.global.generatedEs2panda._MemberExpressionIsIgnoreBoxConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.MemberExpression = MemberExpression;
function isMemberExpression(node) {
    return node instanceof MemberExpression;
}
exports.isMemberExpression = isMemberExpression;
if (!reexport_for_generated_1.nodeByType.has(45)) {
    reexport_for_generated_1.nodeByType.set(45, MemberExpression);
}
//# sourceMappingURL=MemberExpression.js.map