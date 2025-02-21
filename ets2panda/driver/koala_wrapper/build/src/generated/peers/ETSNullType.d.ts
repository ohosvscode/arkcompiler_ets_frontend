import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class ETSNullType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createETSNullType(): ETSNullType;
    static updateETSNullType(original?: ETSNullType): ETSNullType;
}
export declare function isETSNullType(node: AstNode): node is ETSNullType;
//# sourceMappingURL=ETSNullType.d.ts.map