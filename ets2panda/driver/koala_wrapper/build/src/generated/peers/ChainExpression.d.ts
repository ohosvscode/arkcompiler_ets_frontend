import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class ChainExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createChainExpression(expression?: Expression): ChainExpression;
    static updateChainExpression(original?: ChainExpression, expression?: Expression): ChainExpression;
    get getExpressionConst(): Expression | undefined;
    get getExpression(): Expression | undefined;
}
export declare function isChainExpression(node: AstNode): node is ChainExpression;
//# sourceMappingURL=ChainExpression.d.ts.map