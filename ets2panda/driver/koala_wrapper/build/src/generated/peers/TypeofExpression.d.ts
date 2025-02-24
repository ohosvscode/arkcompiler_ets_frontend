import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class TypeofExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createTypeofExpression(argument?: Expression): TypeofExpression;
    static updateTypeofExpression(original?: TypeofExpression, argument?: Expression): TypeofExpression;
    get argumentConst(): Expression | undefined;
}
export declare function isTypeofExpression(node: AstNode): node is TypeofExpression;
//# sourceMappingURL=TypeofExpression.d.ts.map