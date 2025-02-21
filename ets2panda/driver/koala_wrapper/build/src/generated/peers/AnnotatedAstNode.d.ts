import { AstNode, KNativePointer } from "../../reexport-for-generated";
export declare abstract class AnnotatedAstNode extends AstNode {
    constructor(pointer: KNativePointer);
}
export declare function isAnnotatedAstNode(node: AstNode): node is AnnotatedAstNode;
//# sourceMappingURL=AnnotatedAstNode.d.ts.map