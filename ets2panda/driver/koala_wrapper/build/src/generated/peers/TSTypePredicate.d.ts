import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
export declare class TSTypePredicate extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSTypePredicate(parameterName: Expression | undefined, typeAnnotation: TypeNode | undefined, asserts: boolean): TSTypePredicate;
    static updateTSTypePredicate(original: TSTypePredicate | undefined, parameterName: Expression | undefined, typeAnnotation: TypeNode | undefined, asserts: boolean): TSTypePredicate;
    get parameterNameConst(): Expression | undefined;
    get typeAnnotationConst(): TypeNode | undefined;
    get assertsConst(): boolean;
}
export declare function isTSTypePredicate(node: AstNode): node is TSTypePredicate;
//# sourceMappingURL=TSTypePredicate.d.ts.map