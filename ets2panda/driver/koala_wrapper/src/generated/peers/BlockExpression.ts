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
import { Statement } from "./Statement"
export class BlockExpression extends Expression {
     constructor(pointer: KNativePointer) {
        assertValidPeer(pointer, 154)
        super(pointer)
        console.warn("Warning: stub node BlockExpression")
    }
    get statementsConst(): readonly Statement[] {
        return unpackNodeArray(global.generatedEs2panda._BlockExpressionStatementsConst(global.context, this.peer))
    }
    get statements(): readonly Statement[] {
        return unpackNodeArray(global.generatedEs2panda._BlockExpressionStatements(global.context, this.peer))
    }
}
export function isBlockExpression(node: AstNode): node is BlockExpression {
    return node instanceof BlockExpression
}
if (!nodeByType.has(154)) {
    nodeByType.set(154, BlockExpression)
}