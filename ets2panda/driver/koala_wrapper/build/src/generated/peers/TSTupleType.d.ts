import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSTupleType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSTupleType(elementTypes: readonly TypeNode[], elementTypesLen: number): TSTupleType;
    static updateTSTupleType(original: TSTupleType | undefined, elementTypes: readonly TypeNode[], elementTypesLen: number): TSTupleType;
    get elementTypeConst(): readonly TypeNode[];
}
export declare function isTSTupleType(node: AstNode): node is TSTupleType;
//# sourceMappingURL=TSTupleType.d.ts.map