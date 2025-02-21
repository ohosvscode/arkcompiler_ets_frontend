import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSIndexedAccessType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSIndexedAccessType(objectType?: TypeNode, indexType?: TypeNode): TSIndexedAccessType;
    static updateTSIndexedAccessType(original?: TSIndexedAccessType, objectType?: TypeNode, indexType?: TypeNode): TSIndexedAccessType;
    get objectTypeConst(): TypeNode | undefined;
    get indexTypeConst(): TypeNode | undefined;
}
export declare function isTSIndexedAccessType(node: AstNode): node is TSIndexedAccessType;
//# sourceMappingURL=TSIndexedAccessType.d.ts.map