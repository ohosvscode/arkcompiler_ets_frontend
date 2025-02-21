import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSObjectKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSObjectKeyword(): TSObjectKeyword;
    static updateTSObjectKeyword(original?: TSObjectKeyword): TSObjectKeyword;
}
export declare function isTSObjectKeyword(node: AstNode): node is TSObjectKeyword;
//# sourceMappingURL=TSObjectKeyword.d.ts.map