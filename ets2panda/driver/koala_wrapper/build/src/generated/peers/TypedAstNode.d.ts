import { AstNode, KNativePointer } from "../../reexport-for-generated";
export declare abstract class TypedAstNode extends AstNode {
    constructor(pointer: KNativePointer);
}
export declare function isTypedAstNode(node: AstNode): node is TypedAstNode;
//# sourceMappingURL=TypedAstNode.d.ts.map