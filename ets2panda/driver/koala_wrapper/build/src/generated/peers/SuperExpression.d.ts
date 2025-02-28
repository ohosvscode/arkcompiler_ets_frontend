import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class SuperExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createSuperExpression(): SuperExpression;
    static updateSuperExpression(original?: SuperExpression): SuperExpression;
}
export declare function isSuperExpression(node: AstNode): node is SuperExpression;
//# sourceMappingURL=SuperExpression.d.ts.map