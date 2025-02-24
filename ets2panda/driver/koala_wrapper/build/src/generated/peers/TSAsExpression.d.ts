import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { AnnotatedExpression } from "./AnnotatedExpression";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
export declare class TSAsExpression extends AnnotatedExpression {
    constructor(pointer: KNativePointer);
    static createTSAsExpression(expression: Expression | undefined, typeAnnotation: TypeNode | undefined, isConst: boolean): TSAsExpression;
    static updateTSAsExpression(original: TSAsExpression | undefined, expression: Expression | undefined, typeAnnotation: TypeNode | undefined, isConst: boolean): TSAsExpression;
    get exprConst(): Expression | undefined;
    get isConstConst(): boolean;
    get typeAnnotationConst(): TypeNode | undefined;
}
export declare function isTSAsExpression(node: AstNode): node is TSAsExpression;
//# sourceMappingURL=TSAsExpression.d.ts.map