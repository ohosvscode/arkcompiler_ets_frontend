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
exports.isMethodDefinition = exports.MethodDefinition = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const ClassElement_1 = require("./ClassElement");
class MethodDefinition extends ClassElement_1.ClassElement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 47);
        super(pointer);
        console.warn("Warning: stub node MethodDefinition");
    }
    static createMethodDefinition(kind, key, value, modifiers, isComputed) {
        return new MethodDefinition(reexport_for_generated_1.global.generatedEs2panda._CreateMethodDefinition(reexport_for_generated_1.global.context, kind, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(value), modifiers, isComputed));
    }
    static updateMethodDefinition(original, kind, key, value, modifiers, isComputed) {
        return new MethodDefinition(reexport_for_generated_1.global.generatedEs2panda._UpdateMethodDefinition(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), kind, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(value), modifiers, isComputed));
    }
    get kindConst() {
        return reexport_for_generated_1.global.generatedEs2panda._MethodDefinitionKindConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isConstructorConst() {
        return reexport_for_generated_1.global.generatedEs2panda._MethodDefinitionIsConstructorConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isExtensionMethodConst() {
        return reexport_for_generated_1.global.generatedEs2panda._MethodDefinitionIsExtensionMethodConst(reexport_for_generated_1.global.context, this.peer);
    }
    get overloadsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._MethodDefinitionOverloadsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get baseOverloadMethodConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._MethodDefinitionBaseOverloadMethodConst(reexport_for_generated_1.global.context, this.peer));
    }
    get baseOverloadMethod() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._MethodDefinitionBaseOverloadMethod(reexport_for_generated_1.global.context, this.peer));
    }
    get asyncPairMethodConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._MethodDefinitionAsyncPairMethodConst(reexport_for_generated_1.global.context, this.peer));
    }
    get asyncPairMethod() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._MethodDefinitionAsyncPairMethod(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.MethodDefinition = MethodDefinition;
function isMethodDefinition(node) {
    return node instanceof MethodDefinition;
}
exports.isMethodDefinition = isMethodDefinition;
if (!reexport_for_generated_1.nodeByType.has(47)) {
    reexport_for_generated_1.nodeByType.set(47, MethodDefinition);
}
//# sourceMappingURL=MethodDefinition.js.map