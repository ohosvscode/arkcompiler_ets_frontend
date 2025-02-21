import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
export declare abstract class AnnotatedExpression extends Expression {
    constructor(pointer: KNativePointer);
    get typeAnnotationConst(): TypeNode | undefined;
}
export declare function isAnnotatedExpression(node: AstNode): node is AnnotatedExpression;
//# sourceMappingURL=AnnotatedExpression.d.ts.map