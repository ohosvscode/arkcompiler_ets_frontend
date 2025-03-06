import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class ExpressionStatement extends Statement {
    constructor(pointer: KNativePointer);
    static createExpressionStatement(expr?: Expression): ExpressionStatement;
    static updateExpressionStatement(original?: ExpressionStatement, expr?: Expression): ExpressionStatement;
    get getExpressionConst(): Expression | undefined;
    get getExpression(): Expression | undefined;
}
export declare function isExpressionStatement(node: AstNode): node is ExpressionStatement;
//# sourceMappingURL=ExpressionStatement.d.ts.map