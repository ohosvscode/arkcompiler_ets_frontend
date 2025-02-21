import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Es2pandaTokenType } from "./../Es2pandaEnums";
export declare class UnaryExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createUnaryExpression(argument: Expression | undefined, unaryOperator: Es2pandaTokenType): UnaryExpression;
    static updateUnaryExpression(original: UnaryExpression | undefined, argument: Expression | undefined, unaryOperator: Es2pandaTokenType): UnaryExpression;
    get operatorTypeConst(): Es2pandaTokenType;
    get argument(): Expression | undefined;
    get argumentConst(): Expression | undefined;
}
export declare function isUnaryExpression(node: AstNode): node is UnaryExpression;
//# sourceMappingURL=UnaryExpression.d.ts.map