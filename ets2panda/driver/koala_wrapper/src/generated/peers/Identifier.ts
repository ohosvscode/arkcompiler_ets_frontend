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

import { AnnotatedExpression } from "./AnnotatedExpression"
import { TypeNode } from "./TypeNode"
import { Decorator } from "./Decorator"
export class Identifier extends AnnotatedExpression {
     constructor(pointer: KNativePointer) {
        assertValidPeer(pointer, 36)
        super(pointer)
        console.warn("Warning: stub node Identifier")
    }
    static createIdentifier(): Identifier {
        return new Identifier(global.generatedEs2panda._CreateIdentifier(global.context))
    }
    static updateIdentifier(original?: Identifier): Identifier {
        return new Identifier(global.generatedEs2panda._UpdateIdentifier(global.context, passNode(original)))
    }
    static create1Identifier(name: string): Identifier {
        return new Identifier(global.generatedEs2panda._CreateIdentifier1(global.context, name))
    }
    static update1Identifier(original: Identifier | undefined, name: string): Identifier {
        return new Identifier(global.generatedEs2panda._UpdateIdentifier1(global.context, passNode(original), name))
    }
    static create2Identifier(name: string, typeAnnotation?: TypeNode): Identifier {
        return new Identifier(global.generatedEs2panda._CreateIdentifier2(global.context, name, passNode(typeAnnotation)))
    }
    static update2Identifier(original: Identifier | undefined, name: string, typeAnnotation?: TypeNode): Identifier {
        return new Identifier(global.generatedEs2panda._UpdateIdentifier2(global.context, passNode(original), name, passNode(typeAnnotation)))
    }
    get nameConst(): string {
        return global.generatedEs2panda._IdentifierNameConst(global.context, this.peer)
    }
    get name(): string {
        return global.generatedEs2panda._IdentifierName(global.context, this.peer)
    }
    get decoratorsConst(): readonly Decorator[] {
        return unpackNodeArray(global.generatedEs2panda._IdentifierDecoratorsConst(global.context, this.peer))
    }
    get isErrorPlaceHolderConst(): boolean {
        return global.generatedEs2panda._IdentifierIsErrorPlaceHolderConst(global.context, this.peer)
    }
    get isOptionalConst(): boolean {
        return global.generatedEs2panda._IdentifierIsOptionalConst(global.context, this.peer)
    }
    get isReferenceConst(): boolean {
        return global.generatedEs2panda._IdentifierIsReferenceConst(global.context, this.peer)
    }
    get isTdzConst(): boolean {
        return global.generatedEs2panda._IdentifierIsTdzConst(global.context, this.peer)
    }
    get isAccessorConst(): boolean {
        return global.generatedEs2panda._IdentifierIsAccessorConst(global.context, this.peer)
    }
    get isMutatorConst(): boolean {
        return global.generatedEs2panda._IdentifierIsMutatorConst(global.context, this.peer)
    }
    get isReceiverConst(): boolean {
        return global.generatedEs2panda._IdentifierIsReceiverConst(global.context, this.peer)
    }
    get isPrivateIdentConst(): boolean {
        return global.generatedEs2panda._IdentifierIsPrivateIdentConst(global.context, this.peer)
    }
    get isIgnoreBoxConst(): boolean {
        return global.generatedEs2panda._IdentifierIsIgnoreBoxConst(global.context, this.peer)
    }
    get isAnnotationDeclConst(): boolean {
        return global.generatedEs2panda._IdentifierIsAnnotationDeclConst(global.context, this.peer)
    }
    get isAnnotationUsageConst(): boolean {
        return global.generatedEs2panda._IdentifierIsAnnotationUsageConst(global.context, this.peer)
    }
    get typeAnnotationConst(): TypeNode | undefined {
        return unpackNode(global.generatedEs2panda._IdentifierTypeAnnotationConst(global.context, this.peer))
    }
}
export function isIdentifier(node: AstNode): node is Identifier {
    return node instanceof Identifier
}
if (!nodeByType.has(36)) {
    nodeByType.set(36, Identifier)
}