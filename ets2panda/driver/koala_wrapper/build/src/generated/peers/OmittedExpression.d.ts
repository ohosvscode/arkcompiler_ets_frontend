import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class OmittedExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createOmittedExpression(): OmittedExpression;
    static updateOmittedExpression(original?: OmittedExpression): OmittedExpression;
}
export declare function isOmittedExpression(node: AstNode): node is OmittedExpression;
//# sourceMappingURL=OmittedExpression.d.ts.map