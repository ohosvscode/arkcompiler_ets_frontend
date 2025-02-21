import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSNeverKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSNeverKeyword(): TSNeverKeyword;
    static updateTSNeverKeyword(original?: TSNeverKeyword): TSNeverKeyword;
}
export declare function isTSNeverKeyword(node: AstNode): node is TSNeverKeyword;
//# sourceMappingURL=TSNeverKeyword.d.ts.map