import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
export declare class TSTypeParameterInstantiation extends Expression {
    constructor(pointer: KNativePointer);
    static createTSTypeParameterInstantiation(params: readonly TypeNode[], paramsLen: number): TSTypeParameterInstantiation;
    static updateTSTypeParameterInstantiation(original: TSTypeParameterInstantiation | undefined, params: readonly TypeNode[], paramsLen: number): TSTypeParameterInstantiation;
    get paramsConst(): readonly TypeNode[];
}
export declare function isTSTypeParameterInstantiation(node: AstNode): node is TSTypeParameterInstantiation;
//# sourceMappingURL=TSTypeParameterInstantiation.d.ts.map