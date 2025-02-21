import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Literal } from "./Literal";
export declare class NullLiteral extends Literal {
    constructor(pointer: KNativePointer);
    static createNullLiteral(): NullLiteral;
    static updateNullLiteral(original?: NullLiteral): NullLiteral;
}
export declare function isNullLiteral(node: AstNode): node is NullLiteral;
//# sourceMappingURL=NullLiteral.d.ts.map