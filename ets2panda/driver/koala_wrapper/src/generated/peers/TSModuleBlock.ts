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
export class TSModuleBlock extends Statement {
     constructor(pointer: KNativePointer) {
        assertValidPeer(pointer, 114)
        super(pointer)
        console.warn("Warning: stub node TSModuleBlock")
    }
    get statementsConst(): readonly Statement[] {
        return unpackNodeArray(global.generatedEs2panda._TSModuleBlockStatementsConst(global.context, this.peer))
    }
}
export function isTSModuleBlock(node: AstNode): node is TSModuleBlock {
    return node instanceof TSModuleBlock
}
if (!nodeByType.has(114)) {
    nodeByType.set(114, TSModuleBlock)
}