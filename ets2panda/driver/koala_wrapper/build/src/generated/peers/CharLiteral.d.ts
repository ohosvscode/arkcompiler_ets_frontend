import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Literal } from "./Literal";
export declare class CharLiteral extends Literal {
    constructor(pointer: KNativePointer);
    static createCharLiteral(): CharLiteral;
    static updateCharLiteral(original?: CharLiteral): CharLiteral;
}
export declare function isCharLiteral(node: AstNode): node is CharLiteral;
//# sourceMappingURL=CharLiteral.d.ts.map