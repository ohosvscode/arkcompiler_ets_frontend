import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Es2pandaTokenType } from "./../Es2pandaEnums";
export declare abstract class AssignmentExpression extends Expression {
    constructor(pointer: KNativePointer);
    get leftConst(): Expression | undefined;
    get left(): Expression | undefined;
    get right(): Expression | undefined;
    get rightConst(): Expression | undefined;
    get resultConst(): Expression | undefined;
    get result(): Expression | undefined;
    get operatorTypeConst(): Es2pandaTokenType;
    get isLogicalExtendedConst(): boolean;
    get isIgnoreConstAssignConst(): boolean;
}
export declare function isAssignmentExpression(node: AstNode): node is AssignmentExpression;
//# sourceMappingURL=AssignmentExpression.d.ts.map