import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSVoidKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSVoidKeyword(): TSVoidKeyword;
    static updateTSVoidKeyword(original?: TSVoidKeyword): TSVoidKeyword;
}
export declare function isTSVoidKeyword(node: AstNode): node is TSVoidKeyword;
//# sourceMappingURL=TSVoidKeyword.d.ts.map