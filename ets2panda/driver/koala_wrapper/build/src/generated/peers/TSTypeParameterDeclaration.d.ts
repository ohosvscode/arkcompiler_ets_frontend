import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TSTypeParameter } from "./TSTypeParameter";
export declare class TSTypeParameterDeclaration extends Expression {
    constructor(pointer: KNativePointer);
    static createTSTypeParameterDeclaration(params: readonly TSTypeParameter[], paramsLen: number, requiredParams: number): TSTypeParameterDeclaration;
    static updateTSTypeParameterDeclaration(original: TSTypeParameterDeclaration | undefined, params: readonly TSTypeParameter[], paramsLen: number, requiredParams: number): TSTypeParameterDeclaration;
    get paramsConst(): readonly TSTypeParameter[];
    get requiredParamsConst(): number;
}
export declare function isTSTypeParameterDeclaration(node: AstNode): node is TSTypeParameterDeclaration;
//# sourceMappingURL=TSTypeParameterDeclaration.d.ts.map