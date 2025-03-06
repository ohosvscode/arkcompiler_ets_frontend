import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { ETSTypeReferencePart } from "./ETSTypeReferencePart";
export declare class ETSTypeReference extends TypeNode {
    constructor(pointer: KNativePointer);
    static createETSTypeReference(part?: ETSTypeReferencePart): ETSTypeReference;
    static updateETSTypeReference(original?: ETSTypeReference, part?: ETSTypeReferencePart): ETSTypeReference;
    get part(): ETSTypeReferencePart | undefined;
    get partConst(): ETSTypeReferencePart | undefined;
}
export declare function isETSTypeReference(node: AstNode): node is ETSTypeReference;
//# sourceMappingURL=ETSTypeReference.d.ts.map