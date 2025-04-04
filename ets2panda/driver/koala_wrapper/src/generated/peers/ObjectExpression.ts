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
import { Expression } from "./Expression"
import { Decorator } from "./Decorator"
import { TypeNode } from "./TypeNode"
export abstract class ObjectExpression extends AnnotatedExpression {
     constructor(pointer: KNativePointer) {
        super(pointer)
        console.warn("Warning: stub node ObjectExpression")
    }
    get propertiesConst(): readonly Expression[] {
        return unpackNodeArray(global.generatedEs2panda._ObjectExpressionPropertiesConst(global.context, this.peer))
    }
    get isDeclarationConst(): boolean {
        return global.generatedEs2panda._ObjectExpressionIsDeclarationConst(global.context, this.peer)
    }
    get isOptionalConst(): boolean {
        return global.generatedEs2panda._ObjectExpressionIsOptionalConst(global.context, this.peer)
    }
    get decoratorsConst(): readonly Decorator[] {
        return unpackNodeArray(global.generatedEs2panda._ObjectExpressionDecoratorsConst(global.context, this.peer))
    }
    get typeAnnotationConst(): TypeNode | undefined {
        return unpackNode(global.generatedEs2panda._ObjectExpressionTypeAnnotationConst(global.context, this.peer))
    }
}
export function isObjectExpression(node: AstNode): node is ObjectExpression {
    return node instanceof ObjectExpression
}