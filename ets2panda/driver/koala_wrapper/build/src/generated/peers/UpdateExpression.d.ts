import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Es2pandaTokenType } from "./../Es2pandaEnums";
export declare class UpdateExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createUpdateExpression(argument: Expression | undefined, updateOperator: Es2pandaTokenType, isPrefix: boolean): UpdateExpression;
    static updateUpdateExpression(original: UpdateExpression | undefined, argument: Expression | undefined, updateOperator: Es2pandaTokenType, isPrefix: boolean): UpdateExpression;
    get operatorTypeConst(): Es2pandaTokenType;
    get argument(): Expression | undefined;
    get argumentConst(): Expression | undefined;
    get isPrefixConst(): boolean;
}
export declare function isUpdateExpression(node: AstNode): node is UpdateExpression;
//# sourceMappingURL=UpdateExpression.d.ts.map