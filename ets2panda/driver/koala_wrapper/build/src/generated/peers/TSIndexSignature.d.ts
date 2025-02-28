import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypedAstNode } from "./TypedAstNode";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
export declare class TSIndexSignature extends TypedAstNode {
    constructor(pointer: KNativePointer);
    static createTSIndexSignature(param: Expression | undefined, typeAnnotation: TypeNode | undefined, readonly_arg: boolean): TSIndexSignature;
    static updateTSIndexSignature(original: TSIndexSignature | undefined, param: Expression | undefined, typeAnnotation: TypeNode | undefined, readonly_arg: boolean): TSIndexSignature;
    get paramConst(): Expression | undefined;
    get typeAnnotationConst(): TypeNode | undefined;
    get readonlyConst(): boolean;
}
export declare function isTSIndexSignature(node: AstNode): node is TSIndexSignature;
//# sourceMappingURL=TSIndexSignature.d.ts.map