import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSBooleanKeyword extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSBooleanKeyword(): TSBooleanKeyword;
    static updateTSBooleanKeyword(original?: TSBooleanKeyword): TSBooleanKeyword;
}
export declare function isTSBooleanKeyword(node: AstNode): node is TSBooleanKeyword;
//# sourceMappingURL=TSBooleanKeyword.d.ts.map