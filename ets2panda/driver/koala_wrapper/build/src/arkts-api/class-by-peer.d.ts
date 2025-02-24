import { Es2pandaAstNodeType } from "../Es2pandaEnums";
import { KNativePointer } from "@koalaui/interop";
import { AstNode } from "./peers/AstNode";
export declare const nodeByType: Map<Es2pandaAstNodeType, new (peer: KNativePointer) => AstNode>;
export declare function classByPeer<T extends AstNode>(peer: KNativePointer): T;
//# sourceMappingURL=class-by-peer.d.ts.map