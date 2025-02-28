import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { AnnotationUsage } from "./AnnotationUsage";
export declare abstract class TypeNode extends Expression {
    constructor(pointer: KNativePointer);
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
}
export declare function isTypeNode(node: AstNode): node is TypeNode;
//# sourceMappingURL=TypeNode.d.ts.map