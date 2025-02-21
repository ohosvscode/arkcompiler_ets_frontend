import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { AnnotatedExpression } from "./AnnotatedExpression";
import { Expression } from "./Expression";
import { Decorator } from "./Decorator";
import { TypeNode } from "./TypeNode";
export declare abstract class ObjectExpression extends AnnotatedExpression {
    constructor(pointer: KNativePointer);
    get propertiesConst(): readonly Expression[];
    get isDeclarationConst(): boolean;
    get isOptionalConst(): boolean;
    get decoratorsConst(): readonly Decorator[];
    get typeAnnotationConst(): TypeNode | undefined;
}
export declare function isObjectExpression(node: AstNode): node is ObjectExpression;
//# sourceMappingURL=ObjectExpression.d.ts.map