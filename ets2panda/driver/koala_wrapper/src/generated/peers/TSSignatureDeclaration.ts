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

import { TypedAstNode } from "./TypedAstNode"
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration"
import { Expression } from "./Expression"
import { TypeNode } from "./TypeNode"
import { Es2pandaTSSignatureDeclarationKind } from "./../Es2pandaEnums"
export class TSSignatureDeclaration extends TypedAstNode {
     constructor(pointer: KNativePointer) {
        assertValidPeer(pointer, 106)
        super(pointer)
        console.warn("Warning: stub node TSSignatureDeclaration")
    }
    get typeParamsConst(): TSTypeParameterDeclaration | undefined {
        return unpackNode(global.generatedEs2panda._TSSignatureDeclarationTypeParamsConst(global.context, this.peer))
    }
    get typeParams(): TSTypeParameterDeclaration | undefined {
        return unpackNode(global.generatedEs2panda._TSSignatureDeclarationTypeParams(global.context, this.peer))
    }
    get paramsConst(): readonly Expression[] {
        return unpackNodeArray(global.generatedEs2panda._TSSignatureDeclarationParamsConst(global.context, this.peer))
    }
    get returnTypeAnnotationConst(): TypeNode | undefined {
        return unpackNode(global.generatedEs2panda._TSSignatureDeclarationReturnTypeAnnotationConst(global.context, this.peer))
    }
    get returnTypeAnnotation(): TypeNode | undefined {
        return unpackNode(global.generatedEs2panda._TSSignatureDeclarationReturnTypeAnnotation(global.context, this.peer))
    }
    get kindConst(): Es2pandaTSSignatureDeclarationKind {
        return global.generatedEs2panda._TSSignatureDeclarationKindConst(global.context, this.peer)
    }
}
export function isTSSignatureDeclaration(node: AstNode): node is TSSignatureDeclaration {
    return node instanceof TSSignatureDeclaration
}
if (!nodeByType.has(106)) {
    nodeByType.set(106, TSSignatureDeclaration)
}