import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSArrayType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSArrayType(elementType?: TypeNode): TSArrayType;
    static updateTSArrayType(original?: TSArrayType, elementType?: TypeNode): TSArrayType;
    get elementTypeConst(): TypeNode | undefined;
}
export declare function isTSArrayType(node: AstNode): node is TSArrayType;
//# sourceMappingURL=TSArrayType.d.ts.map