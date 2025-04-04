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

import { Expression } from "./Expression"
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration"
import { TypeNode } from "./TypeNode"
export class TSMethodSignature extends AstNode {
     constructor(pointer: KNativePointer) {
        assertValidPeer(pointer, 105)
        super(pointer)
        console.warn("Warning: stub node TSMethodSignature")
    }
    get keyConst(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._TSMethodSignatureKeyConst(global.context, this.peer))
    }
    get key(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._TSMethodSignatureKey(global.context, this.peer))
    }
    get typeParamsConst(): TSTypeParameterDeclaration | undefined {
        return unpackNode(global.generatedEs2panda._TSMethodSignatureTypeParamsConst(global.context, this.peer))
    }
    get typeParams(): TSTypeParameterDeclaration | undefined {
        return unpackNode(global.generatedEs2panda._TSMethodSignatureTypeParams(global.context, this.peer))
    }
    get paramsConst(): readonly Expression[] {
        return unpackNodeArray(global.generatedEs2panda._TSMethodSignatureParamsConst(global.context, this.peer))
    }
    get returnTypeAnnotationConst(): TypeNode | undefined {
        return unpackNode(global.generatedEs2panda._TSMethodSignatureReturnTypeAnnotationConst(global.context, this.peer))
    }
    get returnTypeAnnotation(): TypeNode | undefined {
        return unpackNode(global.generatedEs2panda._TSMethodSignatureReturnTypeAnnotation(global.context, this.peer))
    }
    get computedConst(): boolean {
        return global.generatedEs2panda._TSMethodSignatureComputedConst(global.context, this.peer)
    }
    get optionalConst(): boolean {
        return global.generatedEs2panda._TSMethodSignatureOptionalConst(global.context, this.peer)
    }
}
export function isTSMethodSignature(node: AstNode): node is TSMethodSignature {
    return node instanceof TSMethodSignature
}
if (!nodeByType.has(105)) {
    nodeByType.set(105, TSMethodSignature)
}