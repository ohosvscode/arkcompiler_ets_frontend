import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSNumberKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSNumberKeyword(): TSNumberKeyword;
    static updateTSNumberKeyword(original?: TSNumberKeyword): TSNumberKeyword;
}
export declare function isTSNumberKeyword(node: AstNode): node is TSNumberKeyword;
//# sourceMappingURL=TSNumberKeyword.d.ts.map