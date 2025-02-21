import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration";
import { TypeNode } from "./TypeNode";
export declare class TSMethodSignature extends AstNode {
    constructor(pointer: KNativePointer);
    get keyConst(): Expression | undefined;
    get key(): Expression | undefined;
    get typeParamsConst(): TSTypeParameterDeclaration | undefined;
    get typeParams(): TSTypeParameterDeclaration | undefined;
    get paramsConst(): readonly Expression[];
    get returnTypeAnnotationConst(): TypeNode | undefined;
    get returnTypeAnnotation(): TypeNode | undefined;
    get computedConst(): boolean;
    get optionalConst(): boolean;
}
export declare function isTSMethodSignature(node: AstNode): node is TSMethodSignature;
//# sourceMappingURL=TSMethodSignature.d.ts.map