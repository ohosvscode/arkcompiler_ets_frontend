import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Identifier } from "./Identifier";
import { TSTypeParameterInstantiation } from "./TSTypeParameterInstantiation";
export declare class NamedType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createNamedType(name?: Identifier): NamedType;
    static updateNamedType(original?: NamedType, name?: Identifier): NamedType;
    get nameConst(): Identifier | undefined;
    get typeParamsConst(): TSTypeParameterInstantiation | undefined;
    get isNullableConst(): boolean;
}
export declare function isNamedType(node: AstNode): node is NamedType;
//# sourceMappingURL=NamedType.d.ts.map