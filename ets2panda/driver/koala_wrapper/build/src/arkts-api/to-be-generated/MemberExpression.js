"use strict";
/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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
exports.MemberExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
class MemberExpression extends reexport_for_generated_1.AstNode {
    constructor(peer) {
        (0, reexport_for_generated_1.assertValidPeer)(peer, reexport_for_generated_1.Es2pandaAstNodeType.AST_NODE_TYPE_MEMBER_EXPRESSION);
        super(peer);
    }
    static create(object, property, kind, computed, optional) {
        return new MemberExpression(reexport_for_generated_1.global.generatedEs2panda._CreateMemberExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(object), (0, reexport_for_generated_1.passNode)(property), kind, computed, optional));
    }
    dumpMessage() {
        return ` <kind: ${this.kind}>`;
    }
    get object() {
        return (0, reexport_for_generated_1.unpackNonNullableNode)(reexport_for_generated_1.global.generatedEs2panda._MemberExpressionObject(reexport_for_generated_1.global.context, this.peer));
    }
    get property() {
        return (0, reexport_for_generated_1.unpackNonNullableNode)(reexport_for_generated_1.global.generatedEs2panda._MemberExpressionProperty(reexport_for_generated_1.global.context, this.peer));
    }
    get kind() {
        return reexport_for_generated_1.global.generatedEs2panda._MemberExpressionKindConst(reexport_for_generated_1.global.context, this.peer);
    }
    get computed() {
        return reexport_for_generated_1.global.generatedEs2panda._MemberExpressionIsComputedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get optional() {
        return false; // todo: no corresponding method in es2panda
    }
}
exports.MemberExpression = MemberExpression;
//# sourceMappingURL=MemberExpression.js.map