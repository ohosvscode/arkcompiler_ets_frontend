import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class ConditionalExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createConditionalExpression(test?: Expression, consequent?: Expression, alternate?: Expression): ConditionalExpression;
    static updateConditionalExpression(original?: ConditionalExpression, test?: Expression, consequent?: Expression, alternate?: Expression): ConditionalExpression;
    get testConst(): Expression | undefined;
    get test(): Expression | undefined;
    get consequentConst(): Expression | undefined;
    get consequent(): Expression | undefined;
    get alternateConst(): Expression | undefined;
    get alternate(): Expression | undefined;
}
export declare function isConditionalExpression(node: AstNode): node is ConditionalExpression;
//# sourceMappingURL=ConditionalExpression.d.ts.map