/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
    withStringResult,
    KNativePointer,
    KStringPtr as KString,
    KStringArrayPtr as KStringArray,
    Wrapper,
    withString,
    withStringArray,
    KInt,
    nullptr,
} from '@koalaui/interop';
import { NativePtrDecoder } from './bridge'
import { global } from './koala/arkts-api/static/global';
import * as path from "node:path"
import { AstNode, StringLiteral, allFlags } from "./generated/ets2panda"
import { classByPeer } from "./koala/class-by-peer"
import { Es2pandaScriptFunctionFlags } from "./koala/generated/Es2pandaEnums"
import * as koala from "./koala"

export class NativeObjectWrapper extends Wrapper {
    private _context: KNativePointer;

    readonly peer: KNativePointer;
    // constructor(context: KNativePointer, instance: KNativePointer) {
    //     super(instance);
    //     this._context = context;
    // }
    constructor(instance: KNativePointer) {
        super(instance);
        this._context = global.context;
        this.peer = instance;
    }

    get context(): KNativePointer {
        return this._context;
    }

    get instance(): KNativePointer {
        return this.ptr;
    }
}

export function acceptStringResult(str: KNativePointer): string {
    let ret = withStringResult(str);
    return ret !== undefined ? ret : '';
}

export function passString(str: string | undefined): string {
    if (str === undefined) {
        return ""
    }
    return withString(str, (it: string) => it)
}

export function passStringArray(strings: string[]): KStringArray {
    return withStringArray(strings, (it: string[]) => it);
}

export function acceptNativeObjectArrayResult<T extends Wrapper>(arrayObject: KNativePointer, factory: (instance: KNativePointer) => T): T[] {
    return new NativePtrDecoder().decode(arrayObject).map(factory);
}

export function unpackNonNullableNode<T extends AstNode>(peer: KNativePointer): T {
    if (peer === nullptr) {
        throwError('peer is NULLPTR (maybe you should use unpackNode)')
    }
    return classByPeer(peer) as T
}

export function unpackNode<T extends AstNode>(peer: KNativePointer): T | undefined {
    if (peer === nullptr) {
        return undefined
    }
    return classByPeer(peer) as T
}

export function passNode(node: AstNode | undefined): KNativePointer {
    return node?.peer ?? nullptr
}

// meaning unpackNonNullableNodeArray
export function unpackNodeArray<T extends AstNode>(nodesPtr: KNativePointer): T[] {
    if (nodesPtr === nullptr) {
        throwError('nodesPtr is NULLPTR (maybe you should use unpackNodeArray)')
    }
    return (new NativePtrDecoder())
        .decode(nodesPtr)
        .map((peer: KNativePointer) => unpackNonNullableNode(peer))
}

export function passNodeArray(nodes: readonly AstNode[] | undefined): BigUint64Array {
    return new BigUint64Array(
        nodes?.map(node => BigInt(node.peer)) ?? []
    )
}

export function unpackNonNullableObject<T extends NativeObjectWrapper>(type: { new (peer: KNativePointer): T }, peer: KNativePointer): T {
    if (peer === nullptr) {
        throwError('peer is NULLPTR (maybe you should use unpackObject)')
    }
    return new type(peer)
}

export function unpackObject<T extends NativeObjectWrapper>(type: { new (peer: KNativePointer): T }, peer: KNativePointer): T | undefined {
    if (peer === nullptr) {
        return undefined
    }
    return new type(peer)
}

export function unpackString(peer: KNativePointer): string {
    return withStringResult(peer) ?? throwError(`failed to unpack (peer shouldn't be NULLPTR)`)
}

export function passNodeWithNewModifiers<T extends AstNode>(node: T, modifiers: KInt): T {
    return (unpackNonNullableNode(node.peer) as T).updateModifiers(modifiers)
}

export function scriptFunctionHasBody(peer: KNativePointer): boolean {
    const flags = global.generatedEs2panda._ScriptFunctionFlagsConst(global.context, peer)
    return (flags & Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_EXTERNAL) === 0
        && (flags & Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_EXTERNAL_OVERLOAD) === 0
}

// TODO: remove this
// TODO: update scopes and other data
export function updatePeerByNode<T extends AstNode>(peer: KNativePointer, original: T | undefined): KNativePointer {
    if (peer === nullptr) {
        throwError('updatePeerByNode called on NULLPTR')
    }
    if (original === undefined) {
        return peer
    }
    global.generatedEs2panda._AstNodeSetOriginalNode(global.context, peer, original.peer)
    global.generatedEs2panda._AstNodeSetParent(global.context, peer, global.generatedEs2panda._AstNodeParent(global.context, original.peer))
    global.es2panda._AstNodeUpdateChildren(global.context, peer)
    global.generatedEs2panda._AstNodeClearModifier(global.context, peer, allFlags)
    global.generatedEs2panda._AstNodeAddModifier(global.context, peer, original.modifiers)
    global.es2panda._AstNodeUpdateChildren(global.context, peer)
    return peer
}

// TODO: update scopes and other data
export function updateNodeByNode<T extends AstNode>(node: T, original: AstNode): T {
    if (original.peer === nullptr) {
        throwError('update called on NULLPTR')
    }
    global.generatedEs2panda._AstNodeSetOriginalNode(global.context, node.peer, original.peer)
    global.generatedEs2panda._AstNodeSetParent(global.context, node.peer, global.generatedEs2panda._AstNodeParent(global.context, original.peer))
    global.es2panda._AstNodeUpdateChildren(global.context, node.peer)
    global.generatedEs2panda._AstNodeClearModifier(global.context, node.peer, allFlags)
    global.generatedEs2panda._AstNodeAddModifier(global.context, node.peer, original.modifiers)
    global.es2panda._AstNodeUpdateChildren(global.context, node.peer)
    return node
}

export function resolveSource(source: StringLiteral): StringLiteral {
    return koala.factory.createStringLiteral(
        path.resolve(source.str).toString()
    )
}

export function throwError(error: string): never {
    throw new Error(error)
}

export function withWarning<T>(value: T, message: string): T {
    console.warn(message)
    return value
}

export function isNumber(value: any): value is number {
    return typeof value === `number`
}

// TODO: the lowerings insert %% and other special symbols
// into names of temporary variables.
// Until we keep feeding ast dumps back to the parser
// this function is needed.
export function filterSource(text: string): string {
    return text
        .replaceAll(/%/g, "_")
        .replaceAll(/#/g, "_")
        .replaceAll("<cctor>", "_cctor_")
}
