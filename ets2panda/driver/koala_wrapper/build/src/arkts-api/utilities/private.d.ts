import { KInt, KNativePointer as KPtr, KNativePointer } from "@koalaui/interop";
import type { AstNode } from "../peers/AstNode";
import { ArktsObject } from "../peers/ArktsObject";
import { Es2pandaAstNodeType } from "../../Es2pandaEnums";
export declare const arrayOfNullptr: BigUint64Array;
export declare const allFlags: number;
export declare function assertValidPeer(peer: KPtr, expectedKind: Es2pandaAstNodeType): void;
export declare function unpackNonNullableNode<T extends AstNode>(peer: KNativePointer): T;
export declare function unpackNode<T extends AstNode>(peer: KNativePointer): T | undefined;
export declare function passNode(node: AstNode | undefined): KNativePointer;
export declare function unpackNodeArray<T extends AstNode>(nodesPtr: KNativePointer): T[];
export declare function passNodeArray(nodes: readonly AstNode[] | undefined): BigUint64Array;
export declare function unpackNonNullableObject<T extends ArktsObject>(type: {
    new (peer: KNativePointer): T;
}, peer: KNativePointer): T;
export declare function unpackObject<T extends ArktsObject>(type: {
    new (peer: KNativePointer): T;
}, peer: KNativePointer): T | undefined;
export declare function unpackString(peer: KNativePointer): string;
export declare function passString(str: string | undefined): string;
export declare function passStringArray(strings: readonly string[]): string[];
export declare function passNodeWithNewModifiers<T extends AstNode>(node: T, modifiers: KInt): T;
export declare function scriptFunctionHasBody(peer: KNativePointer): boolean;
export declare function updatePeerByNode<T extends AstNode>(peer: KNativePointer, original: T | undefined): KNativePointer;
export declare function updateNodeByNode<T extends AstNode>(node: T, original: AstNode): T;
export declare function nodeType(node: AstNode): Es2pandaAstNodeType;
//# sourceMappingURL=private.d.ts.map