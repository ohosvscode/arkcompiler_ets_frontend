import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { AnnotatedExpression } from "./AnnotatedExpression";
import { Expression } from "./Expression";
import { Decorator } from "./Decorator";
import { TypeNode } from "./TypeNode";
export declare abstract class SpreadElement extends AnnotatedExpression {
    constructor(pointer: KNativePointer);
    get argumentConst(): Expression | undefined;
    get argument(): Expression | undefined;
    get isOptionalConst(): boolean;
    get decoratorsConst(): readonly Decorator[];
    get typeAnnotationConst(): TypeNode | undefined;
}
export declare function isSpreadElement(node: AstNode): node is SpreadElement;
//# sourceMappingURL=SpreadElement.d.ts.map