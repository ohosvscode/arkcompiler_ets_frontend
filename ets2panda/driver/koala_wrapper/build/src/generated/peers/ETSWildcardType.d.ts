import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { ETSTypeReference } from "./ETSTypeReference";
import { Es2pandaModifierFlags } from "./../Es2pandaEnums";
export declare class ETSWildcardType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createETSWildcardType(typeReference: ETSTypeReference | undefined, flags: Es2pandaModifierFlags): ETSWildcardType;
    static updateETSWildcardType(original: ETSWildcardType | undefined, typeReference: ETSTypeReference | undefined, flags: Es2pandaModifierFlags): ETSWildcardType;
    get typeReference(): ETSTypeReference | undefined;
    get typeReferenceConst(): ETSTypeReference | undefined;
}
export declare function isETSWildcardType(node: AstNode): node is ETSWildcardType;
//# sourceMappingURL=ETSWildcardType.d.ts.map