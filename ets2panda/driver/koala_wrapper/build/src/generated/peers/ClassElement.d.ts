import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypedStatement } from "./TypedStatement";
import { Expression } from "./Expression";
import { Decorator } from "./Decorator";
export declare abstract class ClassElement extends TypedStatement {
    constructor(pointer: KNativePointer);
    get key(): Expression | undefined;
    get keyConst(): Expression | undefined;
    get value(): Expression | undefined;
    get valueConst(): Expression | undefined;
    get decoratorsConst(): readonly Decorator[];
    get isComputedConst(): boolean;
}
export declare function isClassElement(node: AstNode): node is ClassElement;
//# sourceMappingURL=ClassElement.d.ts.map