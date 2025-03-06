import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { AnnotatedExpression } from "./AnnotatedExpression";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
export declare class TSTypeAssertion extends AnnotatedExpression {
    constructor(pointer: KNativePointer);
    static createTSTypeAssertion(typeAnnotation?: TypeNode, expression?: Expression): TSTypeAssertion;
    static updateTSTypeAssertion(original?: TSTypeAssertion, typeAnnotation?: TypeNode, expression?: Expression): TSTypeAssertion;
    get getExpressionConst(): Expression | undefined;
    get typeAnnotationConst(): TypeNode | undefined;
}
export declare function isTSTypeAssertion(node: AstNode): node is TSTypeAssertion;
//# sourceMappingURL=TSTypeAssertion.d.ts.map