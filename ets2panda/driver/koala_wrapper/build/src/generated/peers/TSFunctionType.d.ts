import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration";
import { Expression } from "./Expression";
export declare class TSFunctionType extends TypeNode {
    constructor(pointer: KNativePointer);
    get typeParamsConst(): TSTypeParameterDeclaration | undefined;
    get typeParams(): TSTypeParameterDeclaration | undefined;
    get paramsConst(): readonly Expression[];
    get returnTypeConst(): TypeNode | undefined;
    get returnType(): TypeNode | undefined;
}
export declare function isTSFunctionType(node: AstNode): node is TSFunctionType;
//# sourceMappingURL=TSFunctionType.d.ts.map