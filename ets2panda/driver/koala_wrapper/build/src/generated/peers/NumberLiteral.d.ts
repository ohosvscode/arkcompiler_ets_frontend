import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Literal } from "./Literal";
export declare class NumberLiteral extends Literal {
    constructor(pointer: KNativePointer);
    get strConst(): string;
}
export declare function isNumberLiteral(node: AstNode): node is NumberLiteral;
//# sourceMappingURL=NumberLiteral.d.ts.map