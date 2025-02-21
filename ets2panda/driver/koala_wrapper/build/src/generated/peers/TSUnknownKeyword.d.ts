import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSUnknownKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSUnknownKeyword(): TSUnknownKeyword;
    static updateTSUnknownKeyword(original?: TSUnknownKeyword): TSUnknownKeyword;
}
export declare function isTSUnknownKeyword(node: AstNode): node is TSUnknownKeyword;
//# sourceMappingURL=TSUnknownKeyword.d.ts.map