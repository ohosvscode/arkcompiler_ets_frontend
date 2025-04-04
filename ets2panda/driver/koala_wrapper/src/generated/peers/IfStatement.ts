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

import { Statement } from "./Statement"
import { Expression } from "./Expression"
export class IfStatement extends Statement {
     constructor(pointer: KNativePointer) {
        assertValidPeer(pointer, 38)
        super(pointer)
        console.warn("Warning: stub node IfStatement")
    }
    get testConst(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._IfStatementTestConst(global.context, this.peer))
    }
    get test(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._IfStatementTest(global.context, this.peer))
    }
    get consequentConst(): Statement | undefined {
        return unpackNode(global.generatedEs2panda._IfStatementConsequentConst(global.context, this.peer))
    }
    get consequent(): Statement | undefined {
        return unpackNode(global.generatedEs2panda._IfStatementConsequent(global.context, this.peer))
    }
    get alternate(): Statement | undefined {
        return unpackNode(global.generatedEs2panda._IfStatementAlternate(global.context, this.peer))
    }
    get alternateConst(): Statement | undefined {
        return unpackNode(global.generatedEs2panda._IfStatementAlternateConst(global.context, this.peer))
    }
}
export function isIfStatement(node: AstNode): node is IfStatement {
    return node instanceof IfStatement
}
if (!nodeByType.has(38)) {
    nodeByType.set(38, IfStatement)
}