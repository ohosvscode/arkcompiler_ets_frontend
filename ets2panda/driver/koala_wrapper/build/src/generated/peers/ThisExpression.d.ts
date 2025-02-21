import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class ThisExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createThisExpression(): ThisExpression;
    static updateThisExpression(original?: ThisExpression): ThisExpression;
}
export declare function isThisExpression(node: AstNode): node is ThisExpression;
//# sourceMappingURL=ThisExpression.d.ts.map