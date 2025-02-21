import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { TSTypeParameter } from "./TSTypeParameter";
export declare class TSInferType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSInferType(typeParam?: TSTypeParameter): TSInferType;
    static updateTSInferType(original?: TSInferType, typeParam?: TSTypeParameter): TSInferType;
    get typeParamConst(): TSTypeParameter | undefined;
}
export declare function isTSInferType(node: AstNode): node is TSInferType;
//# sourceMappingURL=TSInferType.d.ts.map