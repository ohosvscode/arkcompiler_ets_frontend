import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSUnionType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSUnionType(types: readonly TypeNode[], typesLen: number): TSUnionType;
    static updateTSUnionType(original: TSUnionType | undefined, types: readonly TypeNode[], typesLen: number): TSUnionType;
    get typesConst(): readonly TypeNode[];
}
export declare function isTSUnionType(node: AstNode): node is TSUnionType;
//# sourceMappingURL=TSUnionType.d.ts.map