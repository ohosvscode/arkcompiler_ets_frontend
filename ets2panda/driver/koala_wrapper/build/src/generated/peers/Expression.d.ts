import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypedAstNode } from "./TypedAstNode";
export declare abstract class Expression extends TypedAstNode {
    constructor(pointer: KNativePointer);
    get isGroupedConst(): boolean;
    get isLiteralConst(): boolean;
    get isTypeNodeConst(): boolean;
    get isAnnotatedExpressionConst(): boolean;
}
export declare function isExpression(node: AstNode): node is Expression;
//# sourceMappingURL=Expression.d.ts.map