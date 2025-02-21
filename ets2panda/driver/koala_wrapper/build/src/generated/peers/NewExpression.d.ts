import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class NewExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createNewExpression(callee: Expression | undefined, _arguments: readonly Expression[], argumentsLen: number): NewExpression;
    static updateNewExpression(original: NewExpression | undefined, callee: Expression | undefined, _arguments: readonly Expression[], argumentsLen: number): NewExpression;
    get calleeConst(): Expression | undefined;
    get argumentsConst(): readonly Expression[];
}
export declare function isNewExpression(node: AstNode): node is NewExpression;
//# sourceMappingURL=NewExpression.d.ts.map