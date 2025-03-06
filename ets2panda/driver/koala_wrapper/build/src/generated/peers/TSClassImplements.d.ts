import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TSTypeParameterInstantiation } from "./TSTypeParameterInstantiation";
export declare class TSClassImplements extends Expression {
    constructor(pointer: KNativePointer);
    static createTSClassImplements(expression?: Expression, typeParameters?: TSTypeParameterInstantiation): TSClassImplements;
    static updateTSClassImplements(original?: TSClassImplements, expression?: Expression, typeParameters?: TSTypeParameterInstantiation): TSClassImplements;
    static create1TSClassImplements(expression?: Expression): TSClassImplements;
    static update1TSClassImplements(original?: TSClassImplements, expression?: Expression): TSClassImplements;
    get expr(): Expression | undefined;
    get exprConst(): Expression | undefined;
    get typeParametersConst(): TSTypeParameterInstantiation | undefined;
}
export declare function isTSClassImplements(node: AstNode): node is TSClassImplements;
//# sourceMappingURL=TSClassImplements.d.ts.map