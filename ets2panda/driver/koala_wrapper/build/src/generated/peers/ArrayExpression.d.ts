import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { AnnotatedExpression } from "./AnnotatedExpression";
import { Expression } from "./Expression";
import { Decorator } from "./Decorator";
import { TypeNode } from "./TypeNode";
export declare abstract class ArrayExpression extends AnnotatedExpression {
    constructor(pointer: KNativePointer);
    get elementsConst(): readonly Expression[];
    get elements(): readonly Expression[];
    get isDeclarationConst(): boolean;
    get isOptionalConst(): boolean;
    get decoratorsConst(): readonly Decorator[];
    get typeAnnotationConst(): TypeNode | undefined;
}
export declare function isArrayExpression(node: AstNode): node is ArrayExpression;
//# sourceMappingURL=ArrayExpression.d.ts.map