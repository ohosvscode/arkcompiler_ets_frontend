import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Literal } from "./Literal";
export declare class BigIntLiteral extends Literal {
    constructor(pointer: KNativePointer);
    static createBigIntLiteral(src: string): BigIntLiteral;
    static updateBigIntLiteral(original: BigIntLiteral | undefined, src: string): BigIntLiteral;
    get strConst(): string;
}
export declare function isBigIntLiteral(node: AstNode): node is BigIntLiteral;
//# sourceMappingURL=BigIntLiteral.d.ts.map