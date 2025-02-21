import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSUndefinedKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSUndefinedKeyword(): TSUndefinedKeyword;
    static updateTSUndefinedKeyword(original?: TSUndefinedKeyword): TSUndefinedKeyword;
}
export declare function isTSUndefinedKeyword(node: AstNode): node is TSUndefinedKeyword;
//# sourceMappingURL=TSUndefinedKeyword.d.ts.map