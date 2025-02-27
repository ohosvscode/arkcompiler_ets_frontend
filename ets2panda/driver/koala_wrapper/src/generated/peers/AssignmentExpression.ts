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
import { Es2pandaTokenType } from "./../Es2pandaEnums"
export abstract class AssignmentExpression extends Expression {
     constructor(pointer: KNativePointer) {
        super(pointer)
        console.warn("Warning: stub node AssignmentExpression")
    }
    get leftConst(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._AssignmentExpressionLeftConst(global.context, this.peer))
    }
    get left(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._AssignmentExpressionLeft(global.context, this.peer))
    }
    get right(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._AssignmentExpressionRight(global.context, this.peer))
    }
    get rightConst(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._AssignmentExpressionRightConst(global.context, this.peer))
    }
    get resultConst(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._AssignmentExpressionResultConst(global.context, this.peer))
    }
    get result(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._AssignmentExpressionResult(global.context, this.peer))
    }
    get operatorTypeConst(): Es2pandaTokenType {
        return global.generatedEs2panda._AssignmentExpressionOperatorTypeConst(global.context, this.peer)
    }
    get isLogicalExtendedConst(): boolean {
        return global.generatedEs2panda._AssignmentExpressionIsLogicalExtendedConst(global.context, this.peer)
    }
    get isIgnoreConstAssignConst(): boolean {
        return global.generatedEs2panda._AssignmentExpressionIsIgnoreConstAssignConst(global.context, this.peer)
    }
}
export function isAssignmentExpression(node: AstNode): node is AssignmentExpression {
    return node instanceof AssignmentExpression
}