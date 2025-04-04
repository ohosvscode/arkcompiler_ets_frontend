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

import {
    global,
    passNode,
    passNodeArray,
    unpackNonNullableNode,
    unpackNode,
    unpackNodeArray,
    assertValidPeer,
    AstNode,
    Es2pandaAstNodeType,
    KNativePointer,
    nodeByType
} from "../../reexport-for-generated"

import { ClassElement } from "./ClassElement"
import { Es2pandaMethodDefinitionKind } from "./../Es2pandaEnums"
import { Expression } from "./Expression"
import { Es2pandaModifierFlags } from "./../Es2pandaEnums"
export class MethodDefinition extends ClassElement {
     constructor(pointer: KNativePointer) {
        assertValidPeer(pointer, 47)
        super(pointer)
        console.warn("Warning: stub node MethodDefinition")
    }
    static createMethodDefinition(kind: Es2pandaMethodDefinitionKind, key: Expression | undefined, value: Expression | undefined, modifiers: Es2pandaModifierFlags, isComputed: boolean): MethodDefinition {
        return new MethodDefinition(global.generatedEs2panda._CreateMethodDefinition(global.context, kind, passNode(key), passNode(value), modifiers, isComputed))
    }
    static updateMethodDefinition(original: MethodDefinition | undefined, kind: Es2pandaMethodDefinitionKind, key: Expression | undefined, value: Expression | undefined, modifiers: Es2pandaModifierFlags, isComputed: boolean): MethodDefinition {
        return new MethodDefinition(global.generatedEs2panda._UpdateMethodDefinition(global.context, passNode(original), kind, passNode(key), passNode(value), modifiers, isComputed))
    }
    get kindConst(): Es2pandaMethodDefinitionKind {
        return global.generatedEs2panda._MethodDefinitionKindConst(global.context, this.peer)
    }
    get isConstructorConst(): boolean {
        return global.generatedEs2panda._MethodDefinitionIsConstructorConst(global.context, this.peer)
    }
    get isExtensionMethodConst(): boolean {
        return global.generatedEs2panda._MethodDefinitionIsExtensionMethodConst(global.context, this.peer)
    }
    get overloadsConst(): readonly MethodDefinition[] {
        return unpackNodeArray(global.generatedEs2panda._MethodDefinitionOverloadsConst(global.context, this.peer))
    }
    get baseOverloadMethodConst(): MethodDefinition | undefined {
        return unpackNode(global.generatedEs2panda._MethodDefinitionBaseOverloadMethodConst(global.context, this.peer))
    }
    get baseOverloadMethod(): MethodDefinition | undefined {
        return unpackNode(global.generatedEs2panda._MethodDefinitionBaseOverloadMethod(global.context, this.peer))
    }
    get asyncPairMethodConst(): MethodDefinition | undefined {
        return unpackNode(global.generatedEs2panda._MethodDefinitionAsyncPairMethodConst(global.context, this.peer))
    }
    get asyncPairMethod(): MethodDefinition | undefined {
        return unpackNode(global.generatedEs2panda._MethodDefinitionAsyncPairMethod(global.context, this.peer))
    }
}
export function isMethodDefinition(node: AstNode): node is MethodDefinition {
    return node instanceof MethodDefinition
}
if (!nodeByType.has(47)) {
    nodeByType.set(47, MethodDefinition)
}