import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare abstract class Literal extends Expression {
    constructor(pointer: KNativePointer);
}
export declare function isLiteral(node: AstNode): node is Literal;
//# sourceMappingURL=Literal.d.ts.map