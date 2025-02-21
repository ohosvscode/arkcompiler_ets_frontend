import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
export declare class PrefixAssertionExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createPrefixAssertionExpression(expr?: Expression, type?: TypeNode): PrefixAssertionExpression;
    static updatePrefixAssertionExpression(original?: PrefixAssertionExpression, expr?: Expression, type?: TypeNode): PrefixAssertionExpression;
    get exprConst(): Expression | undefined;
    get typeConst(): TypeNode | undefined;
}
export declare function isPrefixAssertionExpression(node: AstNode): node is PrefixAssertionExpression;
//# sourceMappingURL=PrefixAssertionExpression.d.ts.map