import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class YieldExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createYieldExpression(argument: Expression | undefined, isDelegate: boolean): YieldExpression;
    static updateYieldExpression(original: YieldExpression | undefined, argument: Expression | undefined, isDelegate: boolean): YieldExpression;
    get hasDelegateConst(): boolean;
    get argumentConst(): Expression | undefined;
}
export declare function isYieldExpression(node: AstNode): node is YieldExpression;
//# sourceMappingURL=YieldExpression.d.ts.map