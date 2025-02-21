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
exports.isNamedType = exports.NamedType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class NamedType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 48);
        super(pointer);
        console.warn("Warning: stub node NamedType");
    }
    static createNamedType(name) {
        return new NamedType(reexport_for_generated_1.global.generatedEs2panda._CreateNamedType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(name)));
    }
    static updateNamedType(original, name) {
        return new NamedType(reexport_for_generated_1.global.generatedEs2panda._UpdateNamedType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(name)));
    }
    get nameConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._NamedTypeNameConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._NamedTypeTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isNullableConst() {
        return reexport_for_generated_1.global.generatedEs2panda._NamedTypeIsNullableConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.NamedType = NamedType;
function isNamedType(node) {
    return node instanceof NamedType;
}
exports.isNamedType = isNamedType;
if (!reexport_for_generated_1.nodeByType.has(48)) {
    reexport_for_generated_1.nodeByType.set(48, NamedType);
}
//# sourceMappingURL=NamedType.js.map