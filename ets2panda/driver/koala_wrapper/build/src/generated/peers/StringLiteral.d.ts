import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Literal } from "./Literal";
export declare class StringLiteral extends Literal {
    constructor(pointer: KNativePointer);
    static updateStringLiteral(original?: StringLiteral): StringLiteral;
    static create1StringLiteral(str: string): StringLiteral;
    static update1StringLiteral(original: StringLiteral | undefined, str: string): StringLiteral;
    get strConst(): string;
}
export declare function isStringLiteral(node: AstNode): node is StringLiteral;
//# sourceMappingURL=StringLiteral.d.ts.map