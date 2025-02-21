import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration";
import { Expression } from "./Expression";
export declare class TSConstructorType extends TypeNode {
    constructor(pointer: KNativePointer);
    get typeParamsConst(): TSTypeParameterDeclaration | undefined;
    get typeParams(): TSTypeParameterDeclaration | undefined;
    get paramsConst(): readonly Expression[];
    get returnTypeConst(): TypeNode | undefined;
    get returnType(): TypeNode | undefined;
    get abstractConst(): boolean;
}
export declare function isTSConstructorType(node: AstNode): node is TSConstructorType;
//# sourceMappingURL=TSConstructorType.d.ts.map