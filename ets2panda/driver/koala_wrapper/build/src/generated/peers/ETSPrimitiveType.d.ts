import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Es2pandaPrimitiveType } from "./../Es2pandaEnums";
export declare class ETSPrimitiveType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createETSPrimitiveType(type: Es2pandaPrimitiveType): ETSPrimitiveType;
    static updateETSPrimitiveType(original: ETSPrimitiveType | undefined, type: Es2pandaPrimitiveType): ETSPrimitiveType;
    get getPrimitiveTypeConst(): Es2pandaPrimitiveType;
}
export declare function isETSPrimitiveType(node: AstNode): node is ETSPrimitiveType;
//# sourceMappingURL=ETSPrimitiveType.d.ts.map