import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class ETSUndefinedType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createETSUndefinedType(): ETSUndefinedType;
    static updateETSUndefinedType(original?: ETSUndefinedType): ETSUndefinedType;
}
export declare function isETSUndefinedType(node: AstNode): node is ETSUndefinedType;
//# sourceMappingURL=ETSUndefinedType.d.ts.map