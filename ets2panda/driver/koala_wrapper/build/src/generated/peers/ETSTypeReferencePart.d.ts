import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
import { TSTypeParameterInstantiation } from "./TSTypeParameterInstantiation";
export declare class ETSTypeReferencePart extends TypeNode {
    constructor(pointer: KNativePointer);
    static createETSTypeReferencePart(name?: Expression, typeParams?: TSTypeParameterInstantiation, prev?: ETSTypeReferencePart): ETSTypeReferencePart;
    static updateETSTypeReferencePart(original?: ETSTypeReferencePart, name?: Expression, typeParams?: TSTypeParameterInstantiation, prev?: ETSTypeReferencePart): ETSTypeReferencePart;
    static create1ETSTypeReferencePart(name?: Expression): ETSTypeReferencePart;
    static update1ETSTypeReferencePart(original?: ETSTypeReferencePart, name?: Expression): ETSTypeReferencePart;
    get previous(): ETSTypeReferencePart | undefined;
    get previousConst(): ETSTypeReferencePart | undefined;
    get name(): Expression | undefined;
    get typeParams(): TSTypeParameterInstantiation | undefined;
    get nameConst(): Expression | undefined;
}
export declare function isETSTypeReferencePart(node: AstNode): node is ETSTypeReferencePart;
//# sourceMappingURL=ETSTypeReferencePart.d.ts.map