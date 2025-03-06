import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class OpaqueTypeNode extends TypeNode {
    constructor(pointer: KNativePointer);
    static create1OpaqueTypeNode(): OpaqueTypeNode;
    static update1OpaqueTypeNode(original?: OpaqueTypeNode): OpaqueTypeNode;
}
export declare function isOpaqueTypeNode(node: AstNode): node is OpaqueTypeNode;
//# sourceMappingURL=OpaqueTypeNode.d.ts.map