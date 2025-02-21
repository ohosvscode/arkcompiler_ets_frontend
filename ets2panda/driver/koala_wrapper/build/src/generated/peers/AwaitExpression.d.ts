import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class AwaitExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createAwaitExpression(argument?: Expression): AwaitExpression;
    static updateAwaitExpression(original?: AwaitExpression, argument?: Expression): AwaitExpression;
    get argumentConst(): Expression | undefined;
}
export declare function isAwaitExpression(node: AstNode): node is AwaitExpression;
//# sourceMappingURL=AwaitExpression.d.ts.map