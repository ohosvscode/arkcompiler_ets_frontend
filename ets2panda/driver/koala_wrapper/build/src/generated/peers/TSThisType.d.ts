import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSThisType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSThisType(): TSThisType;
    static updateTSThisType(original?: TSThisType): TSThisType;
}
export declare function isTSThisType(node: AstNode): node is TSThisType;
//# sourceMappingURL=TSThisType.d.ts.map