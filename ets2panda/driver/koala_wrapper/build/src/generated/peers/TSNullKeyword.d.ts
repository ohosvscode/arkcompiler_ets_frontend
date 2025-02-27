import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSNullKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSNullKeyword(): TSNullKeyword;
    static updateTSNullKeyword(original?: TSNullKeyword): TSNullKeyword;
}
export declare function isTSNullKeyword(node: AstNode): node is TSNullKeyword;
//# sourceMappingURL=TSNullKeyword.d.ts.map