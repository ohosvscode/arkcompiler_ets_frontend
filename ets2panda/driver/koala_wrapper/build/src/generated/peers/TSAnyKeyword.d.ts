import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSAnyKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSAnyKeyword(): TSAnyKeyword;
    static updateTSAnyKeyword(original?: TSAnyKeyword): TSAnyKeyword;
}
export declare function isTSAnyKeyword(node: AstNode): node is TSAnyKeyword;
//# sourceMappingURL=TSAnyKeyword.d.ts.map