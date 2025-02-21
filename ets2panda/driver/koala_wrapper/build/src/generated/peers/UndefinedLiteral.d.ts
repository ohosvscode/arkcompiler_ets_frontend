import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Literal } from "./Literal";
export declare class UndefinedLiteral extends Literal {
    constructor(pointer: KNativePointer);
    static createUndefinedLiteral(): UndefinedLiteral;
    static updateUndefinedLiteral(original?: UndefinedLiteral): UndefinedLiteral;
}
export declare function isUndefinedLiteral(node: AstNode): node is UndefinedLiteral;
//# sourceMappingURL=UndefinedLiteral.d.ts.map