import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare abstract class MaybeOptionalExpression extends Expression {
    constructor(pointer: KNativePointer);
    get isOptionalConst(): boolean;
}
export declare function isMaybeOptionalExpression(node: AstNode): node is MaybeOptionalExpression;
//# sourceMappingURL=MaybeOptionalExpression.d.ts.map