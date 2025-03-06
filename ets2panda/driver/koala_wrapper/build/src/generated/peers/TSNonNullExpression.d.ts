import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class TSNonNullExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createTSNonNullExpression(expr?: Expression): TSNonNullExpression;
    static updateTSNonNullExpression(original?: TSNonNullExpression, expr?: Expression): TSNonNullExpression;
    get exprConst(): Expression | undefined;
    get expr(): Expression | undefined;
}
export declare function isTSNonNullExpression(node: AstNode): node is TSNonNullExpression;
//# sourceMappingURL=TSNonNullExpression.d.ts.map