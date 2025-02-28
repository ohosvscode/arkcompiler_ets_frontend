import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { AnnotatedAstNode } from "./AnnotatedAstNode";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
export declare class TSPropertySignature extends AnnotatedAstNode {
    constructor(pointer: KNativePointer);
    static createTSPropertySignature(key: Expression | undefined, typeAnnotation: TypeNode | undefined, computed: boolean, optional_arg: boolean, readonly_arg: boolean): TSPropertySignature;
    static updateTSPropertySignature(original: TSPropertySignature | undefined, key: Expression | undefined, typeAnnotation: TypeNode | undefined, computed: boolean, optional_arg: boolean, readonly_arg: boolean): TSPropertySignature;
    get keyConst(): Expression | undefined;
    get key(): Expression | undefined;
    get computedConst(): boolean;
    get optionalConst(): boolean;
    get readonlyConst(): boolean;
    get typeAnnotationConst(): TypeNode | undefined;
}
export declare function isTSPropertySignature(node: AstNode): node is TSPropertySignature;
//# sourceMappingURL=TSPropertySignature.d.ts.map