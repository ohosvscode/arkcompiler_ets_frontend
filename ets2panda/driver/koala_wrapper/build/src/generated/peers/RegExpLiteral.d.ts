import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Literal } from "./Literal";
import { Es2pandaRegExpFlags } from "./../Es2pandaEnums";
export declare class RegExpLiteral extends Literal {
    constructor(pointer: KNativePointer);
    static createRegExpLiteral(pattern: string, flags: Es2pandaRegExpFlags, flagsStr: string): RegExpLiteral;
    static updateRegExpLiteral(original: RegExpLiteral | undefined, pattern: string, flags: Es2pandaRegExpFlags, flagsStr: string): RegExpLiteral;
    get patternConst(): string;
    get flagsConst(): Es2pandaRegExpFlags;
}
export declare function isRegExpLiteral(node: AstNode): node is RegExpLiteral;
//# sourceMappingURL=RegExpLiteral.d.ts.map