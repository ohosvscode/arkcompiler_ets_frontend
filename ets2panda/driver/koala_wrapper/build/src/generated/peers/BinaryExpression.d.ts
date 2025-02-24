import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Es2pandaTokenType } from "./../Es2pandaEnums";
export declare class BinaryExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createBinaryExpression(left: Expression | undefined, right: Expression | undefined, operatorType: Es2pandaTokenType): BinaryExpression;
    static updateBinaryExpression(original: BinaryExpression | undefined, left: Expression | undefined, right: Expression | undefined, operatorType: Es2pandaTokenType): BinaryExpression;
    get leftConst(): Expression | undefined;
    get left(): Expression | undefined;
    get rightConst(): Expression | undefined;
    get right(): Expression | undefined;
    get resultConst(): Expression | undefined;
    get result(): Expression | undefined;
    get operatorTypeConst(): Es2pandaTokenType;
    get isLogicalConst(): boolean;
    get isLogicalExtendedConst(): boolean;
    get isBitwiseConst(): boolean;
    get isArithmeticConst(): boolean;
}
export declare function isBinaryExpression(node: AstNode): node is BinaryExpression;
//# sourceMappingURL=BinaryExpression.d.ts.map