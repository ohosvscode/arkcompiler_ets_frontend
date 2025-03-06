import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class ETSUnionType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createETSUnionType(types: readonly TypeNode[], typesLen: number): ETSUnionType;
    static updateETSUnionType(original: ETSUnionType | undefined, types: readonly TypeNode[], typesLen: number): ETSUnionType;
    get typesConst(): readonly TypeNode[];
}
export declare function isETSUnionType(node: AstNode): node is ETSUnionType;
//# sourceMappingURL=ETSUnionType.d.ts.map