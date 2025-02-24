import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
import { TSTypeParameterInstantiation } from "./TSTypeParameterInstantiation";
export declare class TSTypeReference extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSTypeReference(typeName?: Expression, typeParams?: TSTypeParameterInstantiation): TSTypeReference;
    static updateTSTypeReference(original?: TSTypeReference, typeName?: Expression, typeParams?: TSTypeParameterInstantiation): TSTypeReference;
    get typeParamsConst(): TSTypeParameterInstantiation | undefined;
    get typeNameConst(): Expression | undefined;
}
export declare function isTSTypeReference(node: AstNode): node is TSTypeReference;
//# sourceMappingURL=TSTypeReference.d.ts.map