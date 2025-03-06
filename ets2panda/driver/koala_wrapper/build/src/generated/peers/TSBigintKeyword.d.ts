import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSBigintKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSBigintKeyword(): TSBigintKeyword;
    static updateTSBigintKeyword(original?: TSBigintKeyword): TSBigintKeyword;
}
export declare function isTSBigintKeyword(node: AstNode): node is TSBigintKeyword;
//# sourceMappingURL=TSBigintKeyword.d.ts.map