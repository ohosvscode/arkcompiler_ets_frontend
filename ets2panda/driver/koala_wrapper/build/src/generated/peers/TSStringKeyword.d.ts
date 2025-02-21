import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSStringKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSStringKeyword(): TSStringKeyword;
    static updateTSStringKeyword(original?: TSStringKeyword): TSStringKeyword;
}
export declare function isTSStringKeyword(node: AstNode): node is TSStringKeyword;
//# sourceMappingURL=TSStringKeyword.d.ts.map